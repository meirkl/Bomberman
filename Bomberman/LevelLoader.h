#pragma once
#include "Grid.h"
#include "Factory.h"
#include <expected>
#include <string>

struct Level {
    Grid tiles;
    std::unique_ptr<Robot> player;
    std::vector<std::unique_ptr<Enemies>> enemies;
};

class LevelLoader {
    std::vector<std::string> files;
public:
    LevelLoader();
    size_t count() const { return files.size(); }
    std::expected<Level, std::string> load(Session& session) const;
};
