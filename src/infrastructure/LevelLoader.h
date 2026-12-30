#pragma once
#include "core/Grid.h"
#include "gameplay/Enemies.h"
#include <expected>
#include <string>

struct StageInfo {
    std::string path, name, difficulty;
    size_t speedTier;
    int seconds;
};

struct Level {
    Grid tiles;
    std::unique_ptr<Robot> player;
    std::vector<std::unique_ptr<Enemies>> enemies;
};

class LevelLoader {
    EnemyCatalog catalog;
    std::vector<StageInfo> stages;

  public:
    LevelLoader();
    const EnemyDefinition& timeoutEnemy() const { return *catalog.find('T'); }
    size_t count() const { return stages.size(); }
    const StageInfo& stage(size_t number) const { return stages.at(number - 1); }
    std::expected<Level, std::string> load(Session& session) const;
};
