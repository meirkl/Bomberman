#pragma once
#include "core/Utilities.h"
#include <algorithm>
#include <vector>

// One immutable snapshot per simulation tick. Equal-time blasts see the same walls.
struct BlastMap {
    enum class Kind { Floor, Wall, Box, Bomb, Flame, Door, Pickup };
    static constexpr int safe() { return 1000000; }
    struct Cell {
        Kind kind = Kind::Floor;
        int ticks = safe();
        ExplosionID shape = CENTER_EXPLOSION;
    };
    int width = 0;
    std::vector<Cell> cells;

    int neighbor(int i, Direction dir) const {
        if (i < 0 || i >= int(cells.size()))
            return -1;
        switch (dir) {
        case UP:
            return i >= width ? i - width : -1;
        case DOWN:
            return i + width < int(cells.size()) ? i + width : -1;
        case LEFT:
            return i % width ? i - 1 : -1;
        case RIGHT:
            return i % width + 1 < width ? i + 1 : -1;
        default:
            return -1;
        }
    }

    void forecast(int radius) {
        std::vector<int> pending;
        for (int i = 0; i < int(cells.size()); ++i)
            if (cells[i].kind == Kind::Bomb)
                pending.push_back(i);

        while (!pending.empty()) {
            auto first = std::min_element(pending.begin(), pending.end(),
                                          [&](int a, int b) { return cells[a].ticks < cells[b].ticks; });
            const int origin = *first, time = cells[origin].ticks;
            pending.erase(first);
            for (auto dir : {UP, DOWN, LEFT, RIGHT}) {
                int i = origin;
                for (int distance = 1; distance <= radius; ++distance) {
                    i = neighbor(i, dir);
                    if (i < 0)
                        break;
                    auto& c = cells[i];
                    if (c.kind == Kind::Wall || c.kind == Kind::Door)
                        break;
                    if (c.kind == Kind::Bomb) {
                        c.ticks = std::min(time, c.ticks);
                        break;
                    }
                    if (time < c.ticks) {
                        c.ticks = time;
                        c.shape = distance == radius ? static_cast<ExplosionID>(dir)
                                                     : (dir == UP || dir == DOWN ? VERTICAL_EXPLOSION
                                                                                 : HORIZONTAL_EXPLOSION);
                    }
                    if (c.kind == Kind::Box && c.ticks == time)
                        break;
                }
            }
        }
    }
};
