#pragma once
#include "core/Grid.h"
#include "gameplay/Enemies.h"
#include <expected>
#include <string>

struct Level {
    Grid tiles;
    std::unique_ptr<Robot> player;
    std::vector<std::unique_ptr<Enemies>> enemies;
};

class LevelLoader {
    EnemyCatalog catalog;
    std::vector<std::string> files;

  public:
    LevelLoader();
    const EnemyDefinition& timeoutEnemy() const { return *catalog.find('T'); }
    size_t count() const { return files.size(); }
    std::expected<Level, std::string> load(Session& session) const;
};
