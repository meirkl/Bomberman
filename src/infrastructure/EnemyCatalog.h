#pragma once
#include "ai/SmartEnemy.h"
#include "core/SpriteId.h"
#include <istream>
#include <map>
#include <string>

struct EnemyArt {
    SpriteId right, left, hit;
};

struct EnemyDefinition {
    std::string name;
    Behavior behavior;
    float speed, perStage;
    int points, health;
    EnemyArt art;
    bool boss;
    bool alternate;
};

class EnemyCatalog {
    std::map<char, EnemyDefinition> entries;

  public:
    explicit EnemyCatalog(std::istream& source);
    EnemyCatalog();
    const EnemyDefinition* find(char symbol) const {
        auto i = entries.find(symbol);
        return i == entries.end() ? nullptr : &i->second;
    }
};
