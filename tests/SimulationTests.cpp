#include "core/Simulation.h"
#include "app/LevelSelect.h"
#include "gameplay/Collision.h"
#include <cassert>
#include <iostream>

static void escapePlacedBomb() {
    Simulation game(2);
    auto& enemy = *game.enemies().front();
    enemy.navigation.behavior = Behavior::Hunt;
    const int start = game.grid().index(game.player().collisionCenter());
    // The enemy is in the next cell, but its body overlaps the new bomb.
    const auto center = game.grid().at(start).getPosition() + sf::Vector2f{66, 30};
    enemy.move(center - enemy.collisionCenter());
    game.step({LEFT, true});
    assert(enemy.collisionCenter().x > center.x);
    for (int tick = 1; tick < 90; ++tick)
        game.step({tick < 30 ? LEFT : STAND, false});
    assert(game.state().detonated);
    assert(game.grid().activeTiles().contains(start));
    assert(game.grid().at(start).kind() == TileKind::Flame);
    assert(std::ranges::find(game.grid().changes(), start) != game.grid().changes().end());
    assert(!enemy.dying());
    assert(game.blasts().cells.at(game.grid().index(enemy.collisionCenter())).kind !=
           BlastMap::Kind::Flame);
    for (int tick = 0; tick < 24; ++tick)
        game.step();
    assert(!enemy.dying());
    assert(game.grid().at(start).kind() != TileKind::Flame);
    assert(game.blasts().affected.empty());
    for (const auto& cell : game.blasts().cells)
        assert(cell.ticks == BlastMap::safe() && cell.clearAt == 0);
    for (int index : game.grid().activeTiles())
        assert(game.grid().at(index).kind() == TileKind::Pickup);
}

static void seededGames() {
    Simulation a(7, 2015), b(7, 2015), other(7, 71);
    bool diverged = false;
    for (int i = 0; i < 300; ++i) {
        const Input input{STAND, i % 130 == 0};
        auto outcome = a.step(input);
        other.step(input);
        assert(outcome == b.step(input));
        assert(a.state().score == b.state().score && a.state().lives == b.state().lives);
        assert(a.enemies().size() == b.enemies().size());
        for (size_t j = 0; j < a.enemies().size(); ++j)
            assert(a.enemies()[j]->getPosition() == b.enemies()[j]->getPosition());
        if (!a.enemies().empty() && !other.enemies().empty())
            diverged |= a.enemies().front()->getPosition() != other.enemies().front()->getPosition();
    }
    assert(diverged);
}

// Every possible random exit must be reachable once boxes have been cleared.
static void checkBoard(const Simulation& game) {
    const auto& grid = game.grid();
    int w = grid.width(), h = grid.height();
    const int start = grid.index(game.player().collisionCenter());
    std::vector<bool> visited(w * h);
    std::vector<int> queue{start};
    visited[start] = true;
    for (size_t i = 0; i < queue.size(); ++i) {
        int cell = queue[i];
        assert(cell % w && cell % w != w - 1 && cell >= w && cell < w * (h - 1));
        for (int next : {cell - 1, cell + 1, cell - w, cell + w}) {
            if (!visited[next] && grid.at(next).kind() != TileKind::Wall) {
                visited[next] = true;
                queue.push_back(next);
            }
        }
    }
    for (int i = 0; i < w * h; ++i)
        assert(visited[i] || grid.at(i).kind() == TileKind::Wall);
    for (const auto& enemy : game.enemies())
        for (const auto& tile : grid)
            if (tile.getObject())
                assert(!enemy->collide(*tile.getObject()));
}

static void newStageOpenings() {
    for (size_t stage : {1, 3, 4, 6, 8, 9, 10}) {
        for (unsigned seed = 0; seed < 10; ++seed) {
            Simulation game(stage, seed);
            // Drop a bomb immediately and run down the starting lane.
            for (int tick = 0; tick < 120; ++tick) {
                auto direction = stage == 8 ? UP : RIGHT;
                assert(game.step({tick < 31 ? direction : STAND, tick == 0}) == Outcome::Playing);
                assert(!game.player().dying());
            }
        }
    }
}

int main() {
    newStageOpenings();
    seededGames();
    escapePlacedBomb();
    const LevelLoader campaign;
    constexpr std::array<size_t, 10> counts{2, 6, 6, 7, 10, 9, 10, 12, 13, 15};
    constexpr std::array limits{360, 300, 300, 270, 240, 240, 240, 240, 240, 240};
    assert(campaign.count() == counts.size());
    StageRecords records;
    for (size_t stage = 1; stage <= campaign.count(); ++stage)
        records[campaign.stage(stage).path].practiceClear = true;
    for (size_t stage = 1; stage <= campaign.count(); ++stage) {
        assert(continueStage(campaign, records) == stage);
        records[campaign.stage(stage).path].campaignClear = true;
    }
    assert(continueStage(campaign, records) == campaign.count());
    for (size_t stage = 1; stage <= campaign.count(); ++stage) {
        Simulation game(stage);
        checkBoard(game);
        assert(game.state().stage == stage);
        assert(game.enemies().size() == counts[stage - 1]);
        assert(game.state().secondsLeft() == limits[stage - 1]);
        if (stage <= 3)
            for (const auto& enemy : game.enemies())
                assert(enemy->navigation.behavior == Behavior::Wander);
        assert(game.grid().index({-1, 10}) == -1);
        assert(game.grid().index({game.grid().width() * Grid::side, 0}) == -1);
        int cell = game.grid().index(game.player().collisionCenter());
        game.step({STAND, true});
        assert(game.blasts().cells.at(cell).ticks == 89);
        game.pause(true);
        for (int n = 0; n < 100; n++)
            game.step({RIGHT, true});
        assert(game.blasts().cells.at(cell).ticks == 89 && game.state().ticks == 1);
        game.pause(false);
        for (int n = 0; n < 89; n++)
            game.step();
        assert(game.state().detonated);
        assert(game.grid().activeTiles().contains(cell));
        assert(game.grid().at(cell).kind() == TileKind::Flame);
        assert(std::ranges::find(game.grid().changes(), cell) != game.grid().changes().end());
        assert(game.blasts().cells.at(cell).kind == BlastMap::Kind::Flame);
        game.step();
        assert(game.player().dying());
        game.pause(true);
        auto death = game.player().dying();
        for (int n = 0; n < 90; n++)
            game.step();
        assert(game.player().dying() == death);
        game.pause(false);
        Outcome result{};
        for (int i = 0; i < death; i++)
            result = game.step();
        assert(result == Outcome::Restarted && game.state().lives == 2);
        assert(game.player().protectedNow());
        assert(game.state().secondsLeft() == limits[stage - 1]);
    }
    Simulation fresh;
    assert(fresh.state().stage == 1 && fresh.state().lives == 3);
    Session s;
    Robot r({0, 0}, s);
    s.beginStage(360);
    s.advance();
    Clock clock({0, 0});
    collect(r, clock);
    assert(s.remaining == 360 * Session::hz);
    BombPower p({0, 0});
    collect(r, p);
    collect(r, p);
    assert(r.getBombRadius() == 2 && s.upgrades[0]);
    Grid grid(1);
    grid.append(std::make_unique<Explosion>(DOWN_EXPLOSION, sf::Vector2f{}));
    resolveContacts(grid, r);
    assert(r.dying() == 60);
    s.lives = 1;
    grid.set(0, std::make_unique<Heart>(sf::Vector2f{}));
    resolveContacts(grid, r);
    assert(s.lives == 1);
    std::cout << "All stages, bombs, pause, respawn, pickups and collision passed\n";
}
