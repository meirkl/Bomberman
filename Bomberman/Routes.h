#pragma once
#include "BlastMap.h"

// Reverse BFS. Every reachable cell points one step closer to the goal.
struct Routes {
	std::vector<int> next, distance;
	int goal = -1;

	void build(const BlastMap& map, int target) {
		goal = target;
		next.assign(map.cells.size(), -1);
		distance.assign(map.cells.size(), -1);
		if (target < 0 || target >= int(next.size())) return;
		std::vector<int> queue{ target };
		distance[target] = 0;
		for (size_t n = 0; n < queue.size(); ++n) {
			int from = queue[n];
			for (auto d : { UP, DOWN, RIGHT, LEFT }) {
				int to = map.neighbor(from, d);
				if (to < 0 || distance[to] >= 0 || map.cells[to].kind != BlastMap::Kind::Floor) continue;
				next[to] = from;
				distance[to] = distance[from] + 1;
				queue.push_back(to);
			}
		}
	}
};
