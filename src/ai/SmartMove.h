#pragma once
#include "ai/SmartEnemy.h"
#include <SFML/System/Vector2.hpp>

class SmartMove : public SmartEnemy {
    int escapeFrom = -1;

  public:
    sf::Vector2f nextStep(const Navigation& nav, const BlastMap& map, int cell, sf::Vector2f center,
                          float tileSize, float step, float halfBody = 18.75f);
    int timedEscape(const BlastMap& map, int cell, float tileSize, float step, float halfBody) const;
};
