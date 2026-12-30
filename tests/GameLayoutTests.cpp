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
            assert(v.left >= 0 && v.top >= 0 && v.top + v.height <= screen.y);
            assert(v.left + v.width < l.sidebar * l.scale && (l.sidebar + 328) * l.scale <= screen.x);
            assert(std::abs(v.width / l.camera.width - v.height / l.camera.height) < .001f);
            auto map = l.map();
            assert(map.left >= l.sidebar && map.left + map.width <= l.sidebar + 328);
            assert(std::abs(map.width / world.x - map.height / world.y) < .001f);
            auto check = [&](P p) {
                auto c = l.camera;
                assert(c.left >= 0 && c.top >= 0);
                assert(c.left + c.width <= world.x + .001f && c.top + c.height <= world.y + .001f);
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
                assert(std::abs(l.camera.left - (p.x == 30 ? 0 : world.x - l.camera.width)) < .001f);
                assert(std::abs(l.camera.top - (p.y == 30 ? 0 : world.y - l.camera.height)) < .001f);
            }
            l.follow(world / 2.f);
            assert(l.camera.top > 0 && l.camera.top < (world.y - l.camera.height) / 2);
            l.follow(world / 2.f, true);
            assert(std::abs(l.camera.top - (world.y - l.camera.height) / 2) < .001f);
        }
    }
}
