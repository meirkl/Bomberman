#pragma once
#include "core/Simulation.h"
#include "app/Executable.h"
#include <SFML/Graphics.hpp>

#include "rendering/Hud.h"
class GameBoard : public Executable {
  public:
    explicit GameBoard(sf::RenderWindow& window);
    void run() override;

  private:
    Simulation game;
    Input input;
    Hud hud;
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
    void displayMiniMap();
};
