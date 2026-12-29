#pragma once
#include "Simulation.h"
#include "Executable.h"
#include <SFML/Graphics.hpp>

struct GameInfo {
    GameInfo();
    sf::Text m_stage, m_timer, m_score, m_enemies, m_powerUps, m_level;
};

class GameBoard : public Executable {
public:
    explicit GameBoard(sf::RenderWindow& window);
    void run() override;
private:
    Simulation game;
    Input input;
    GameInfo m_info;
    std::array<std::pair<sf::Sprite, sf::Sprite>, 4> m_powerUpsSprites;
    std::array<sf::Sprite,3> m_robotLivesSprite;
    sf::Sprite m_timerIcon;
    sf::View m_view;
    sf::Vector2f m_centerOfView, m_leftExtremeCorner, m_rightExtremeCorner;
    sf::Clock m_clock, m_sampleClock;
    sf::Time m_deltaTime, m_timePerFrame = sf::seconds(1.f / Session::hz);
    bool m_debug = false;
    int m_frames = 0;
    float m_fps = 0;
    bool processGameEvents();
    void loadLevel();
    void showStageEntry();
    void endGame(const std::string&);
    void display();
    void setCenter();
    void drawStaticObjects();
    void drawDebug();
    void displayHeader();
    void displaySideBar();
    void displayMiniMap();
};
