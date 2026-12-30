#include "infrastructure/ScoreRepository.h"
#include <sqlite3.h>
#include <charconv>
#include <cstdlib>
#include <fstream>
#include <limits>
#include <stdexcept>

namespace fs = std::filesystem;
namespace {
fs::path databasePath() {
#ifdef _WIN32
    const auto root = _wgetenv(L"LOCALAPPDATA");
    const fs::path suffix;
#else
    const auto root = std::getenv("HOME");
#ifdef __APPLE__
    const fs::path suffix = "Library/Application Support";
#else
    if (auto data = std::getenv("XDG_DATA_HOME"); data && fs::path(data).is_absolute())
        return fs::path(data) / "Bomberman/scores.db";
    const fs::path suffix = ".local/share";
#endif
#endif
    if (!root || !*root)
        throw std::runtime_error("Missing user data directory");
    return fs::path(root) / suffix / "Bomberman/scores.db";
}

void check(sqlite3* db, int rc) {
    if (rc != SQLITE_OK)
        throw std::runtime_error(db ? sqlite3_errmsg(db) : sqlite3_errstr(rc));
}

auto prepare(sqlite3* db, const char* sql) {
    sqlite3_stmt* stmt = nullptr;
    check(db, sqlite3_prepare_v2(db, sql, -1, &stmt, nullptr));
    return std::unique_ptr<sqlite3_stmt, decltype(&sqlite3_finalize)>(stmt, sqlite3_finalize);
}

bool next(sqlite3_stmt* stmt) {
    int rc = sqlite3_step(stmt);
    if (rc != SQLITE_ROW && rc != SQLITE_DONE)
        check(sqlite3_db_handle(stmt), rc);
    return rc == SQLITE_ROW;
}

void importScores(ScoreRepository& scores, const fs::path& path) {
    if (!fs::exists(path))
        return;
    std::ifstream in(path);
    if (!in)
        throw std::runtime_error("Cannot open legacy scores");
    in.exceptions(std::ios::badbit);
    for (std::string line; std::getline(in, line);) {
        line.erase(line.find_last_not_of(" \t\r") + 1);
        auto start = line.find_first_not_of(" \t");
        auto space = line.find_first_of(" \t", start);
        auto name = line.find_first_not_of(" \t", space);
        auto end = line.rfind(" - ");
        if (end == std::string::npos || name >= end)
            continue;
        std::size_t points;
        auto last = line.data() + line.size();
        auto parsed = std::from_chars(line.data() + end + 3, last, points);
        if (parsed.ec == std::errc{} && parsed.ptr == last)
            scores.save({line.substr(start, space - start), line.substr(name, end - name), points});
    }
}
} // namespace

void ScoreRepository::Close::operator()(sqlite3* handle) const {
    sqlite3_close(handle);
}

ScoreRepository::ScoreRepository() : ScoreRepository(databasePath(), "Text/score.txt") {}

ScoreRepository::ScoreRepository(const fs::path& database, const fs::path& legacy) {
    if (database.has_parent_path())
        fs::create_directories(database.parent_path());
    sqlite3* handle = nullptr;
    auto path = database.u8string();
    int rc = sqlite3_open(reinterpret_cast<const char*>(path.c_str()), &handle);
    db.reset(handle);
    check(handle, rc);
    check(handle, sqlite3_busy_timeout(handle, 1500));
    auto exec = [&](const char* sql) {
        check(handle, sqlite3_exec(handle, sql, nullptr, nullptr, nullptr));
    };
    // Serialize first launches. Closing on failure rolls back both rows and version.
    exec("BEGIN IMMEDIATE");
    int version;
    {
        auto query = prepare(handle, "PRAGMA user_version");
        if (!next(query.get()))
            throw std::runtime_error("Missing score database version");
        version = sqlite3_column_int(query.get(), 0);
    }
    if (version == 0) {
        exec("CREATE TABLE scores(id INTEGER PRIMARY KEY, date TEXT NOT NULL, name TEXT NOT NULL,"
             "points INTEGER NOT NULL CHECK(points >= 0), stage INTEGER, ticks INTEGER, won INTEGER)");
        exec("CREATE INDEX ranking ON scores(points DESC, id)");
        importScores(*this, legacy);
        exec("PRAGMA user_version=1");
    } else if (version != 1)
        throw std::runtime_error("Unsupported score database version");
    // Additive schema keeps earlier builds able to read the same leaderboard.
    exec("CREATE TABLE IF NOT EXISTS stage_records(map TEXT PRIMARY KEY, "
         "campaign_clear INTEGER NOT NULL DEFAULT 0, practice_clear INTEGER NOT NULL DEFAULT 0, "
         "practice_best INTEGER CHECK(practice_best >= 0))");
    exec("COMMIT");
}

void ScoreRepository::save(const ScoreRow& row) {
    if (row.points > std::numeric_limits<sqlite3_int64>::max())
        throw std::overflow_error("Score exceeds SQLite integer range");
    auto stmt =
        prepare(db.get(), "INSERT INTO scores(date,name,points,stage,ticks,won) VALUES(?,?,?,?,?,?)");
    check(db.get(), sqlite3_bind_text(stmt.get(), 1, row.date.c_str(), -1, SQLITE_TRANSIENT));
    check(db.get(), sqlite3_bind_text(stmt.get(), 2, row.name.c_str(), -1, SQLITE_TRANSIENT));
    check(db.get(), sqlite3_bind_int64(stmt.get(), 3, row.points));
    if (row.stats) {
        check(db.get(), sqlite3_bind_int64(stmt.get(), 4, row.stats->stage));
        check(db.get(), sqlite3_bind_int64(stmt.get(), 5, row.stats->ticks));
        check(db.get(), sqlite3_bind_int(stmt.get(), 6, row.stats->won));
    }
    next(stmt.get());
}

size_t ScoreRepository::count() const {
    auto stmt = prepare(db.get(), "SELECT count(*) FROM scores");
    if (!next(stmt.get()))
        throw std::runtime_error("Cannot count scores");
    return static_cast<size_t>(sqlite3_column_int64(stmt.get(), 0));
}

std::vector<ScoreRow> ScoreRepository::ranked(size_t limit, size_t offset) const {
    if (limit > std::numeric_limits<sqlite3_int64>::max() ||
        offset > std::numeric_limits<sqlite3_int64>::max())
        throw std::overflow_error("Score page exceeds SQLite integer range");
    auto stmt = prepare(
        db.get(),
        "SELECT date,name,points,stage,ticks,won FROM scores ORDER BY points DESC,id LIMIT ? OFFSET ?");
    check(db.get(), sqlite3_bind_int64(stmt.get(), 1, limit));
    check(db.get(), sqlite3_bind_int64(stmt.get(), 2, offset));
    std::vector<ScoreRow> rows;
    auto text = [&](int col) {
        auto value = sqlite3_column_text(stmt.get(), col);
        if (!value)
            throw std::runtime_error("Missing score text");
        return std::string(reinterpret_cast<const char*>(value));
    };
    while (next(stmt.get())) {
        ScoreRow row{text(0), text(1), static_cast<size_t>(sqlite3_column_int64(stmt.get(), 2))};
        if (sqlite3_column_type(stmt.get(), 3) != SQLITE_NULL)
            row.stats = RunStats{static_cast<size_t>(sqlite3_column_int64(stmt.get(), 3)),
                                 static_cast<unsigned>(sqlite3_column_int64(stmt.get(), 4)),
                                 sqlite3_column_int(stmt.get(), 5) != 0};
        rows.push_back(std::move(row));
    }
    return rows;
}

StageRecords ScoreRepository::records() const {
    auto stmt =
        prepare(db.get(), "SELECT map,campaign_clear,practice_clear,practice_best FROM stage_records");
    StageRecords result;
    while (next(stmt.get())) {
        auto& record = result[reinterpret_cast<const char*>(sqlite3_column_text(stmt.get(), 0))];
        record.campaignClear = sqlite3_column_int(stmt.get(), 1);
        record.practiceClear = sqlite3_column_int(stmt.get(), 2);
        if (sqlite3_column_type(stmt.get(), 3) != SQLITE_NULL)
            record.practiceBest = sqlite3_column_int64(stmt.get(), 3);
    }
    return result;
}

void ScoreRepository::clearCampaignStage(const std::string& map) {
    auto stmt = prepare(db.get(), "INSERT INTO stage_records(map,campaign_clear) VALUES(?,1) "
                                  "ON CONFLICT(map) DO UPDATE SET campaign_clear=1");
    check(db.get(), sqlite3_bind_text(stmt.get(), 1, map.c_str(), -1, SQLITE_TRANSIENT));
    next(stmt.get());
}

void ScoreRepository::recordPractice(const std::string& map, size_t points, bool cleared) {
    if (points > std::numeric_limits<sqlite3_int64>::max())
        throw std::overflow_error("Score exceeds SQLite integer range");
    auto stmt =
        prepare(db.get(), "INSERT INTO stage_records(map,practice_best,practice_clear) VALUES(?,?,?) "
                          "ON CONFLICT(map) DO UPDATE SET "
                          "practice_best=max(coalesce(practice_best,0),excluded.practice_best), "
                          "practice_clear=max(practice_clear,excluded.practice_clear)");
    check(db.get(), sqlite3_bind_text(stmt.get(), 1, map.c_str(), -1, SQLITE_TRANSIENT));
    check(db.get(), sqlite3_bind_int64(stmt.get(), 2, points));
    check(db.get(), sqlite3_bind_int(stmt.get(), 3, cleared));
    next(stmt.get());
}
