#pragma once
#include "core/Simulation.h"
#include <SFML/Graphics.hpp>
struct GameInfo {
    GameInfo();
    sf::Text m_stage, m_timer, m_score, m_enemies, m_powerUps, m_level;
};

class Hud {
    GameInfo m_info;
    std::array<std::pair<sf::Sprite, sf::Sprite>, 4> m_powerUpsSprites;
    std::array<sf::Sprite, 3> m_robotLivesSprite;
    sf::Sprite m_timerIcon;
    void sidebar(sf::RenderWindow&, const Simulation&);

  public:
    Hud();
    sf::Text& message() { return m_info.m_level; }
    void draw(sf::RenderWindow&, const Simulation&);
};
