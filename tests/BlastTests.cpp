#include "ai/BlastMap.h"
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

int main() {
    earlyEnds();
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
