#pragma once
#include "LevelLoader.h"

struct Input {
    Direction direction = STAND;
    bool bomb = false;
};

enum class Outcome { Playing, Restarted, Advanced, Lost, Won };

class Simulation {
    Session m_session;
    LevelLoader m_loader;
    Navigation m_nav;
    BlastMap m_blast;
    Grid m_tiles;
    std::vector<std::unique_ptr<Enemies>> m_enemies;
    std::unique_ptr<Robot> m_robot;
    Factory<DoorID, Door> m_doorFactory;
    Factory<EnemyID, Enemies> m_enemyFactory;
    bool m_door = false, m_flood = false;

    void loadLevel();
    void moveRobot(Direction);
    void moveEnemies();
    void explodeBombs();
    void createExit();
    void floodWithEnemies();
public:
    explicit Simulation(size_t stage = 1);
    Simulation(const Simulation&) = delete;
    Simulation& operator=(const Simulation&) = delete;
    Outcome step(Input input = {});
    void pause(bool value) { m_session.paused = value; }
    const Session& state() const { return m_session; }
    const Robot& player() const { return *m_robot; }
    const Grid& grid() const { return m_tiles; }
    const auto& enemies() const { return m_enemies; }
    const BlastMap& blasts() const { return m_blast; }
    const Navigation& routes() const { return m_nav; }
};
