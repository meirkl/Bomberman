#include "core/Simulation.h"
#include "gameplay/Collision.h"

Simulation::Simulation(size_t stage, uint32_t seed) : initialSeed(seed), random(seed) {
    m_session.stage = stage;
    loadLevel();
}

Outcome Simulation::step(Input input) {
    if (terminal != Outcome::Playing)
        return terminal;
    if (!m_session.advance())
        return Outcome::Playing;
    if (m_robot->isDead()) {
        if (--m_session.lives == 0)
            return terminal = Outcome::Lost;
        loadLevel();
        m_robot->protect();
        return Outcome::Restarted;
    }
    if (m_robot->levelCompleted()) {
        if (m_session.stage == m_loader.count())
            return terminal = Outcome::Won;
        ++m_session.stage;
        loadLevel();
        return Outcome::Advanced;
    }
    if (m_session.remaining == 0 && !m_flood)
        floodWithEnemies();
    if (m_enemies.empty() && !m_door)
        createExit();
    if (input.bomb)
        m_robot->dropBomb(m_tiles.find(m_robot->collisionCenter()));
    moveRobot(input.direction);
    explodeBombs();
    m_nav.update(m_blast, m_tiles.index(m_robot->collisionCenter()), input.direction);
    moveEnemies();
    std::erase_if(m_enemies, [&](auto& enemy) {
        if (!enemy->isDead())
            return false;
        m_session.score += enemy->getScore();
        return true;
    });
    for (auto& tile : m_tiles)
        tile.update(random);
    return Outcome::Playing;
}

void Simulation::createExit() {
    std::vector<Tile*> options;
    for (auto& tile : m_tiles)
        if (tile.isEmpty())
            options.push_back(&tile);
    if (options.empty())
        return;
    auto tile = options[randomInt(random, 0, int(options.size()) - 1)];
    tile->setObject(std::make_unique<Door>(tile->getPosition()));
    m_door = true;
}

void Simulation::floodWithEnemies() {
    m_flood = true;
    int count = randomInt(random, 10, 20);
    std::vector<sf::Vector2f> options;
    for (auto& tile : m_tiles)
        if (tile.isEmpty())
            options.push_back(tile.getPosition());
    while (count-- && !options.empty()) {
        auto i = randomInt(random, 0, int(options.size()) - 1);
        m_enemies.push_back(
            std::make_unique<Enemies>(m_loader.timeoutEnemy(), options[i], m_session.stage));
        m_enemies.back()->navigation.random.seed(random());
        options[i] = options.back();
        options.pop_back();
    }
}

void Simulation::loadLevel() {
    auto level = m_loader.load(m_session);
    if (!level)
        throw std::runtime_error(level.error());
    m_session.beginStage();
    m_robot = std::move(level->player);

    m_enemies = std::move(level->enemies);
    for (auto& enemy : m_enemies)
        enemy->navigation.random.seed(random());

    m_tiles = std::move(level->tiles);

    m_flood = false;
    m_door =
        std::ranges::any_of(m_tiles, [](const Tile& t) { return dynamic_cast<Door*>(t.getObject()); });
    m_blast = {};
    m_nav = {};
}

void Simulation::moveRobot(Direction m_robotDirection) {
    sf::Vector2f movement;
    if (m_robotDirection != STAND) {
        switch (m_robotDirection) {
        case UP:
            movement.y -= m_robot->speed();
            break;
        case DOWN:
            movement.y += m_robot->speed();
            break;
        case RIGHT:
            movement.x += m_robot->speed();
            break;
        case LEFT:
            movement.x -= m_robot->speed();
            break;
        default:;
        }
    }
    auto step = movement * (1.f / Session::hz);
    // Ease into a nearby open lane instead of catching the edge of a brick.
    auto tile = m_tiles.find(m_robot->collisionCenter());
    if (tile && m_robotDirection != STAND) {
        const int current = m_tiles.index(m_robot->collisionCenter());
        const int neighbor = m_blast.neighbor(current, m_robotDirection);
        if (neighbor >= 0) {
            auto next = &m_tiles.at(neighbor);
            if (next && !dynamic_cast<Brick*>(next->getObject())) {
                const auto r = tile->getRect();
                const auto delta = sf::Vector2f(r.left + r.width / 2, r.top + r.height / 2) -
                                   m_robot->collisionCenter();
                const float speed = std::abs(step.x) + std::abs(step.y);
                auto assist = [speed](float gap) {
                    return std::abs(gap) <= 19.f ? std::max(-speed, std::min(speed, gap)) : 0.f;
                };
                if (step.x) {
                    step.y = assist(delta.y);
                    if (step.y && std::abs(delta.y) > 11.f)
                        step.x = 0;
                } else if (step.y) {
                    step.x = assist(delta.x);
                    if (step.x && std::abs(delta.x) > 11.f)
                        step.y = 0;
                }
            }
        }
    }
    m_robot->tryToMove(step);

    resolveContacts(m_tiles, *m_robot);
    for (const auto& enemy : m_enemies)
        if (!enemy->dying() && m_robot->collide(*enemy))
            m_robot->collideWithEnemy();
}

void Simulation::moveEnemies() {
    for (const auto& enemy : m_enemies) {
        enemy->tick();
        const float dt = (1.f / Session::hz);
        auto& ai = enemy->navigation;
        if (ai.behavior == Behavior::Wander) {
            enemy->tryToMove({dt, dt});
        } else {
            const auto center = enemy->collisionCenter();
            const auto delta = ai.nextStep(m_nav, m_blast, m_tiles.index(center), center, Grid::side,
                                           enemy->speed() * dt);
            enemy->steer(delta);
        }
        resolveContacts(m_tiles, *enemy);
    }
}

void Simulation::explodeBombs() {
    using Kind = BlastMap::Kind;
    m_blast.width = int(m_tiles.width());
    m_blast.cells.clear();
    for (auto& tile : m_tiles) {
        auto obj = tile.getObject();
        BlastMap::Cell cell;
        if (auto bomb = dynamic_cast<Bomb*>(obj)) {
            cell.kind = Kind::Bomb;
            cell.ticks = bomb->tick();
        } else if (dynamic_cast<HardBrick*>(obj))
            cell.kind = Kind::Wall;
        else if (dynamic_cast<SoftBrick*>(obj))
            cell.kind = Kind::Box;
        else if (dynamic_cast<Door*>(obj))
            cell.kind = Kind::Door;
        else if (dynamic_cast<Explosion*>(obj))
            cell.kind = Kind::Flame;
        else if (obj)
            cell.kind = Kind::Pickup;
        m_blast.cells.push_back(cell);
    }
    m_blast.forecast(int(m_robot->getBombRadius()));
    for (int i = 0; i < int(m_blast.cells.size()); ++i) {
        auto& cell = m_blast.cells[i];
        if (cell.ticks != 0)
            continue;
        auto& tile = m_tiles.at(i);
        if (cell.kind == Kind::Bomb) {
            m_robot->returnBomb();
            m_session.detonated = true;
        }
        if (auto flame = dynamic_cast<Explosion*>(tile.getObject()))
            flame->add(cell.shape);
        else
            tile.setObject(
                std::make_unique<Explosion>(cell.shape, tile.getPosition(), cell.kind == Kind::Bomb));
        cell.kind = Kind::Flame;
    }
}
