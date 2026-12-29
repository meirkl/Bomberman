#include "gameplay/Enemies.h"
#include <cassert>
#include <sstream>
int main() {
    EnemyCatalog catalog;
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
    std::istringstream custom("T Example evade 70 5 800 2 150 standard");
    EnemyCatalog other(custom);
    Enemies sample(*other.find('T'), {}, 2);
    assert(sample.navigation.behavior == Behavior::Evade && sample.speed() == 75);
    std::istringstream bad("T Example unknown 70 5 800 2 150 standard");
    try {
        EnemyCatalog invalid(bad);
        assert(false);
    } catch (const std::runtime_error&) {
    }
}
