#pragma once
#include <filesystem>
#include <memory>
#include <optional>
#include <string>
#include <vector>

struct sqlite3;

struct RunStats {
    std::size_t stage;
    unsigned ticks;
    bool won;
};

struct ScoreRow {
    std::string date, name;
    std::size_t points;
    std::optional<RunStats> stats = std::nullopt;
};

class ScoreRepository {
    struct Close {
        void operator()(sqlite3*) const;
    };
    std::unique_ptr<sqlite3, Close> db;

  public:
    ScoreRepository();
    ScoreRepository(const std::filesystem::path& database, const std::filesystem::path& legacy);
    void save(const ScoreRow& row);
    size_t count() const;
    std::vector<ScoreRow> ranked(size_t limit, size_t offset = 0) const;
};
