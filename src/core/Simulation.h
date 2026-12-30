#pragma once
#include "infrastructure/LevelLoader.h"

struct Input {
    Direction direction = STAND;
    bool bomb = false;
};

enum class RunMode { Campaign, Practice };

enum class Outcome { Playing, Restarted, Advanced, Lost, Won };

class Simulation {
    RunMode mode;
    uint32_t initialSeed;
    std::mt19937 random;
    Outcome terminal = Outcome::Playing;
    Session m_session;
    LevelLoader m_loader;
    Navigation m_nav;
    BlastMap m_blast;
    Grid m_tiles;
    std::vector<std::unique_ptr<Enemies>> m_enemies;
    std::unique_ptr<Robot> m_robot;
    bool m_door = false, m_flood = false;

    void loadLevel();
    void moveRobot(Direction);
    void moveEnemies();
    void explodeBombs();
    void createExit();
    void floodWithEnemies();

  public:
    explicit Simulation(size_t stage = 1, uint32_t seed = std::random_device{}(),
                        RunMode mode = RunMode::Campaign);
    bool practicing() const { return mode == RunMode::Practice; }
    const StageInfo& stageInfo() const { return m_loader.stage(m_session.stage); }
    size_t stageCount() const { return m_loader.count(); }
    uint32_t seed() const { return initialSeed; }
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
