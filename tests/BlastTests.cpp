#include "ai/BlastMap.h"
#include "gameplay/Explosion.h"
#include <cassert>
#include <iostream>

static void earlyEnds() {
    using K = BlastMap::Kind;
    BlastMap map;
    map.width = 7;
    map.cells.resize(49);
    map.cells[24] = {K::Bomb, 0};
    map.cells[10].kind = K::Wall;
    map.cells[38].kind = K::Door;
    map.cells[22].kind = K::Box;
    map.forecast(5);
    assert(map.cells[17].shape == UP_EXPLOSION);
    assert(map.cells[31].shape == DOWN_EXPLOSION);
    assert(map.cells[22].shape == LEFT_EXPLOSION);
    assert(map.cells[27].shape == RIGHT_EXPLOSION);
    assert(map.cells[23].shape == HORIZONTAL_EXPLOSION);
    for (int i : {10, 38, 21, 28})
        assert(map.cells[i].ticks == BlastMap::safe());
}

static void overlappingBlasts() {
    using K = BlastMap::Kind;
    BlastMap map;
    map.width = 5;
    map.cells.resize(25);
    map.cells[2] = map.cells[10] = {K::Bomb, 0};
    map.forecast(3);
    assert(map.cells[12].shape == CENTER_EXPLOSION);
    assert(map.cells[13].shape == RIGHT_EXPLOSION);
    assert(map.cells[17].shape == DOWN_EXPLOSION);

    map.cells.assign(25, {});
    map.cells[10] = map.cells[14] = {K::Bomb, 0};
    map.forecast(2);
    assert(map.cells[12].shape == HORIZONTAL_EXPLOSION);
}

static void staggeredBlasts() {
    Explosion flame(HORIZONTAL_EXPLOSION, {});
    for (int i = 0; i < 12; ++i)
        flame.tick();
    flame.add(VERTICAL_EXPLOSION);
    for (int i = 0; i < 24; ++i) {
        assert(!flame.isExpired() && !flame.bombOrigin());
        assert(flame.age() == i);
        assert(flame.activeSprite() == (i < 12 ? SpriteId::FlameCenter : SpriteId::FlameVertical));
        flame.tick();
    }
    assert(flame.isExpired());
    Explosion origin(CENTER_EXPLOSION, {}, true);
    assert(origin.bombOrigin());
    origin.add(LEFT_EXPLOSION);
    assert(!origin.bombOrigin());
}

int main() {
    // A bomb rescheduled by a chain must not extend the flame at its old deadline.
    BlastMap chain;
    chain.width = 5;
    chain.cells.resize(5);
    chain.cells[1] = {BlastMap::Kind::Bomb, 7};
    chain.cells[2] = {BlastMap::Kind::Bomb, 87};
    chain.forecast(2);
    assert(chain.cells[4].clearAt == 7 + flameDuration);
    assert(chain.affected.size() == 5);
    staggeredBlasts();
    earlyEnds();
    overlappingBlasts();
    using K = BlastMap::Kind;
    BlastMap map;
    map.width = 7;
    map.cells.resize(21);
    map.cells[8] = {K::Bomb, 80};
    map.cells[10] = {K::Bomb, 40};
    map.cells[12] = {K::Bomb, 0};
    map.cells[3].kind = K::Wall;
    map.cells[19].kind = K::Door;
    map.forecast(2);
    for (int i = 7; i <= 13; ++i)
        assert(map.cells[i].ticks == 0);
    for (int i : {3, 6, 14, 19})
        assert(map.cells[i].ticks == map.safe());
    assert(map.cells[8].shape == CENTER_EXPLOSION);
    assert(map.cells[17].ticks == 0);

    map.cells.assign(21, {});
    map.cells[7] = {K::Bomb, 12};
    map.cells[8].kind = K::Box;
    map.cells[10] = {K::Bomb, 55};
    map.forecast(4);
    assert(map.cells[8].ticks == 12);
    assert(map.cells[9].ticks == 55 && map.cells[10].ticks == 55);
    std::cout << "Chain timing, wall, door, box and edge tests passed\n";
}
