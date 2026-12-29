#include "ai/SmartEnemy.h"

using Kind = BlastMap::Kind;

bool Navigation::update(const BlastMap& map, int player, Direction facing) {
    if (player < 0 || player >= int(map.cells.size()))
        return false;
    bool changed = player != chase.goal || facing != heading || width != map.width ||
                   terrain.size() != map.cells.size();
    terrain.resize(map.cells.size());
    for (size_t i = 0; i < terrain.size(); ++i) {
        auto key = static_cast<unsigned char>(int(map.cells[i].kind) * 2 + urgent(map.cells[i]));
        if (terrain[i] != key)
            changed = true;
        terrain[i] = key;
    }
    if (!changed)
        return false;
    width = map.width;
    heading = facing;
    auto open = [&](int i) { return map.cells[i].kind == Kind::Floor; };
    auto safe = [&](int i) { return open(i) && !urgent(map.cells[i]); };
    chase.build(map, {player}, safe);
    ghost.build(map, {player}, [&](int i) {
        return safe(i) || (map.cells[i].kind == Kind::Box && !urgent(map.cells[i]));
    });

    // Look ahead only as far as the player can walk without hitting a wall.
    int ahead = player;
    for (int step = 0; step < 3; ++step) {
        int j = map.neighbor(ahead, facing);
        if (j < 0 || !safe(j))
            break;
        ahead = j;
    }
    ambush.build(map, {ahead}, safe);

    // Guard a side exit along the player's projected route.
    int exit = ahead;
    bool vertical = facing == UP || facing == DOWN;
    for (Direction d : {vertical ? LEFT : UP, vertical ? RIGHT : DOWN}) {
        int j = map.neighbor(ahead, d);
        if (j >= 0 && safe(j)) {
            exit = j;
            break;
        }
    }
    flank.build(map, {exit}, safe);

    // Multi-source BFS routes endangered cells to the closest refuge.
    std::vector<int> refuge;
    for (int i = 0; i < int(terrain.size()); ++i)
        if (safe(i))
            refuge.push_back(i);
    escape.build(map, std::move(refuge), open);
    return true;
}

bool SmartEnemy::canEnter(const BlastMap::Cell& c) const {
    return c.kind == Kind::Floor || (behavior == Behavior::Ghost && c.kind == Kind::Box);
}

const Routes& SmartEnemy::route(const Navigation& nav, const BlastMap& map, int i) const {
    if (Navigation::urgent(map.cells[i]))
        return nav.escape;
    if (nav.chase.distance[i] == 1)
        return nav.chase;
    switch (behavior) {
    case Behavior::Ghost:
        return nav.ghost;
    case Behavior::Ambush:
        return nav.ambush;
    case Behavior::Flank:
        return nav.flank;
    default:
        return nav.chase;
    }
}

int SmartEnemy::choose(const Navigation& nav, const BlastMap& map, int i) const {
    const auto& path = route(nav, map, i);
    bool fleeing = Navigation::urgent(map.cells[i]);
    int step = path.next[i];
    if (step >= 0 && canEnter(map.cells[step]) &&
        (fleeing || (behavior != Behavior::Evade && !Navigation::urgent(map.cells[step]))))
        return step;

    // Patrol disconnected regions and avoid immediately doubling back.
    std::vector<int> options;
    for (auto d : {UP, DOWN, RIGHT, LEFT}) {
        int j = map.neighbor(i, d);
        if (j >= 0 && canEnter(map.cells[j]) && !Navigation::urgent(map.cells[j]))
            options.push_back(j);
    }
    if (options.size() > 1)
        options.erase(std::remove(options.begin(), options.end(), previous), options.end());
    if (options.empty())
        return i;
    if (behavior == Behavior::Evade && nav.chase.distance[i] >= 0 && nav.chase.distance[i] <= 4)
        return *std::max_element(options.begin(), options.end(), [&](int a, int b) {
            return nav.chase.distance[a] < nav.chase.distance[b];
        });
    return options[randomInt(0, int(options.size()) - 1)];
}
