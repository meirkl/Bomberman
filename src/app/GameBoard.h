#pragma once
#include "core/Simulation.h"
#include "app/Executable.h"
#include <SFML/Graphics.hpp>

#include "rendering/Hud.h"
class GameBoard : public Executable {
  public:
    explicit GameBoard(sf::RenderWindow& window, ResourceManager& assets, size_t stage = 1,
                       RunMode mode = RunMode::Campaign);
    void run() override;

  private:
    Simulation game;
    Input input;
    Hud hud;
    GameLayout layout;
    GameLayout makeLayout() const;
    sf::Clock m_clock, m_sampleClock;
    sf::Time m_deltaTime, m_timePerFrame = sf::seconds(1.f / Session::hz);
    bool m_debug = false;
    int m_frames = 0;
    float m_fps = 0;
    bool processGameEvents();
    void loadLevel();
    void showStageEntry();
    void endGame(bool won);
    void display();
    void drawWorld();
};
