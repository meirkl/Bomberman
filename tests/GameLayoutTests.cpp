#include "rendering/GameLayout.h"
#include "core/Simulation.h"
#include <cassert>

int main() {
    using P = sf::Vector2f;
    const LevelLoader campaign;
    for (size_t stage = 1; stage <= campaign.count(); ++stage) {
        Simulation game(stage);
        P world(game.grid().width() * Grid::side, game.grid().height() * Grid::side);
        for (sf::Vector2u screen : {sf::Vector2u{1024, 768},
                                    {1280, 800},
                                    {1440, 900},
                                    {1920, 1080},
                                    {3440, 1440},
                                    {5120, 1440}}) {
            GameLayout l(screen, world, Grid::side);
            auto v = l.viewport;
            assert(v.position.x >= 0 && v.position.y >= 0 && v.position.y + v.size.y <= screen.y);
            assert(v.position.x + v.size.x < l.sidebar * l.scale &&
                   (l.sidebar + 328) * l.scale <= screen.x);
            assert(std::abs(v.size.x / l.camera.size.x - v.size.y / l.camera.size.y) < .001f);
            auto map = l.map();
            assert(map.position.x >= l.sidebar && map.position.x + map.size.x <= l.sidebar + 328);
            assert(std::abs(map.size.x / world.x - map.size.y / world.y) < .001f);
            auto check = [&](P p) {
                auto c = l.camera;
                assert(c.position.x >= 0 && c.position.y >= 0);
                assert(c.position.x + c.size.x <= world.x + .001f &&
                       c.position.y + c.size.y <= world.y + .001f);
                assert(c.contains(p));
            };
            auto spawn = game.player().collisionCenter();
            l.follow(spawn, true);
            check(spawn);
            for (P p :
                 {P(world.x - 30, world.y - 30), P(30, world.y - 30), P(world.x - 30, 30), P(30, 30)}) {
                for (int tick = 0; tick < 60; ++tick) {
                    l.follow(p);
                    check(p);
                }
                assert(std::abs(l.camera.position.x - (p.x == 30 ? 0 : world.x - l.camera.size.x)) <
                       .001f);
                assert(std::abs(l.camera.position.y - (p.y == 30 ? 0 : world.y - l.camera.size.y)) <
                       .001f);
            }
            l.follow(world / 2.f);
            assert(l.camera.position.y > 0 && l.camera.position.y < (world.y - l.camera.size.y) / 2);
            l.follow(world / 2.f, true);
            assert(std::abs(l.camera.position.y - (world.y - l.camera.size.y) / 2) < .001f);
        }
    }
}
