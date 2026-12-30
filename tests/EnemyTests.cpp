#include "gameplay/Collision.h"
#include <cassert>
#include <sstream>
static void bombContact(const EnemyDefinition& def) {
    Grid grid(5);
    for (int i = 0; i < 25; ++i)
        grid.append(nullptr);
    grid.at(12).setObject(std::make_unique<Bomb>(sf::Vector2f{120, 120}));
    auto& bomb = *grid.at(12).getObject();
    Enemies enemy(def, {120, 120}, 1);
    // The bomb sprite is narrower than its cell. A trapped enemy near
    // the cell edge still needs to center itself to turn out of the tile.
    enemy.move(sf::Vector2f{175, 150} - enemy.collisionCenter());
    enemy.steer({-3, 0});
    resolveContacts(grid, enemy);
    assert(enemy.collisionCenter().x == 172);
    // Start with the left edge of the body just inside the bomb.
    enemy.move({166 - enemy.getGlobalBounds().left, 0});
    assert(enemy.collide(bomb));
    auto start = enemy.getPosition();
    enemy.steer({-3, 0});
    resolveContacts(grid, enemy);
    assert(enemy.getPosition() == start && enemy.facing() == RIGHT);
    enemy.steer({3, 0});
    resolveContacts(grid, enemy);
    assert(enemy.getPosition().x == start.x + 3);
    enemy.steer({3, 0});
    resolveContacts(grid, enemy);
    assert(!enemy.collide(bomb));
    enemy.steer({-3, 0});
    resolveContacts(grid, enemy);
    assert(!enemy.collide(bomb));
}

int main() {
    EnemyCatalog catalog;
    for (char code : {'B', 'O', 'T', '$'})
        bombContact(*catalog.find(code));
    Enemies boss(*catalog.find('$'), {}, 3);
    assert(boss.health() == 3);
    boss.explode();
    boss.explode();
    assert(boss.health() == 2 && !boss.dying());
    for (int i = 0; i < 90; i++)
        boss.tick();
    boss.explode();
    assert(boss.health() == 1);
    Enemies flanker(*catalog.find('A'), {}, 3, 1);
    assert(flanker.navigation.behavior == Behavior::Flank);
    assert(flanker.speed() == 120);
    const std::string profile = R"({"T":{
        "name":"Example", "behavior":"evade", "speed":70, "perStage":5,
        "points":800, "health":2, "body":"standard",
        "sprites":{"right":"MinvoRight","left":"MinvoLeft","hit":"MinvoHit"}
    }})";
    std::istringstream custom(profile);
    EnemyCatalog other(custom);
    Enemies sample(*other.find('T'), {}, 2);
    assert(sample.navigation.behavior == Behavior::Evade && sample.speed() == 75);
    auto reject = [&](std::string field, std::string replacement) {
        auto data = profile;
        data.replace(data.find(field), field.size(), replacement);
        std::istringstream bad(data);
        try {
            EnemyCatalog invalid(bad);
            assert(false);
        } catch (const std::runtime_error& e) {
            assert(std::string(e.what()).contains("enemies.json"));
        }
    };
    reject("evade", "unknown");
    reject("MinvoRight", "MissingSprite");
    reject("70", "true");
    reject("800", "1.5");
    reject("800", "-1");
    reject("800", "800, \"points\":5");
    reject("T", "R");
    reject("T", "A");
}
