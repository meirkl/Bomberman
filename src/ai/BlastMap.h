#pragma once
#include "core/Utilities.h"
#include <algorithm>
#include <vector>
#include <queue>
#include <ranges>
#include <functional>

// One immutable snapshot per simulation tick. Equal-time blasts see the same walls.
struct BlastMap {
    using Kind = TileKind;
    static constexpr int safe() { return 1000000; }
    struct Cell {
        Kind kind = Kind::Floor;
        int ticks = safe();
        ExplosionID shape = CENTER_EXPLOSION;
        // Exclusive end of the last predicted flame (including any current flame).
        int clearAt = 0;
    };
    int width = 0;
    std::vector<Cell> cells;
    std::vector<int> affected;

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

    bool blocked(int i) const {
        return i < 0 || cells[i].kind == Kind::Wall || cells[i].kind == Kind::Door;
    }

    void forecast(int radius) { forecast(radius, std::views::iota(0, int(cells.size()))); }

    void forecast(int radius, const auto& candidates) {
        affected.clear();
        using Event = std::pair<int, int>; // tick, then tile index for stable ties
        std::priority_queue<Event, std::vector<Event>, std::greater<>> pending;
        for (int i : candidates)
            if (cells[i].kind == Kind::Bomb)
                pending.emplace(cells[i].ticks, i);
        while (!pending.empty()) {
            auto [time, origin] = pending.top();
            pending.pop();
            if (time != cells[origin].ticks)
                continue; // A chain reaction already brought this bomb forward.
            affected.push_back(origin);
            cells[origin].clearAt = time + flameDuration;
            for (auto dir : {UP, DOWN, LEFT, RIGHT}) {
                int i = origin;
                for (int distance = 1; distance <= radius; ++distance) {
                    i = neighbor(i, dir);
                    if (blocked(i))
                        break;
                    auto& c = cells[i];
                    if (c.kind == Kind::Bomb) {
                        if (time < c.ticks) {
                            c.ticks = time;
                            pending.emplace(time, i);
                        }
                        break;
                    }
                    if (c.ticks == safe())
                        affected.push_back(i);
                    c.clearAt = std::max(c.clearAt, time + flameDuration);
                    const bool hitsBox = c.kind == Kind::Box && time <= c.ticks;
                    if (time <= c.ticks) {
                        const bool tip = distance == radius || hitsBox || blocked(neighbor(i, dir));
                        const auto segment =
                            tip ? static_cast<ExplosionID>(dir)
                                : (dir == UP || dir == DOWN ? VERTICAL_EXPLOSION : HORIZONTAL_EXPLOSION);
                        c.shape = time == c.ticks ? joinFlames(c.shape, segment) : segment;
                        c.ticks = time;
                    }
                    if (hitsBox)
                        break;
                }
            }
        }
    }
};
