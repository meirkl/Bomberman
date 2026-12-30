#pragma once
#include "ai/BlastMap.h"

// A reverse BFS can serve every enemy pursuing the same destination.
struct Routes {
    std::vector<int> next, distance;
    int goal = -1;
    unsigned builds = 0;

    template <class Passable>
    void build(const BlastMap& map, std::vector<int> queue, Passable passable) {
        ++builds;
        goal = queue.empty() ? -1 : queue.front();
        next.assign(map.cells.size(), -1);
        distance.assign(map.cells.size(), -1);
        for (int start : queue)
            distance[start] = 0;
        for (size_t n = 0; n < queue.size(); ++n) {
            int from = queue[n];
            for (auto d : {UP, DOWN, RIGHT, LEFT}) {
                int to = map.neighbor(from, d);
                if (to < 0 || distance[to] >= 0 || !passable(to))
                    continue;
                next[to] = from;
                distance[to] = distance[from] + 1;
                queue.push_back(to);
            }
        }
    }
};

struct Navigation {
    Routes chase, ambush, flank, ghost, escape, ghostEscape;
    std::vector<unsigned char> terrain;
    int width = 0;
    Direction heading = STAND;
    bool update(const BlastMap& map, int player, Direction facing);
    static bool urgent(const BlastMap::Cell& c) { return c.ticks < BlastMap::safe(); }
};
