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
    std::vector<ScoreRow> ranked() const;
};
