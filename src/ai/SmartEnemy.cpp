#include "ai/SmartEnemy.h"

using Kind = BlastMap::Kind;

static bool walkable(Kind kind) {
    return kind == Kind::Floor || kind == Kind::Pickup;
}

bool Navigation::update(const BlastMap& map, int player, Direction facing) {
    if (player < 0 || player >= int(map.cells.size()))
        return false;
    const bool resized = width != map.width || terrain.size() != map.cells.size();
    bool regularChanged = resized, ghostChanged = resized;
    terrain.resize(map.cells.size());
    auto open = [&](int i) { return walkable(map.cells[i].kind); };
    auto ghostOpen = [&](int i) { return open(i) || map.cells[i].kind == Kind::Box; };
    auto safe = [&](int i) { return open(i) && !urgent(map.cells[i]); };
    auto ghostSafe = [&](int i) { return ghostOpen(i) && !urgent(map.cells[i]); };
    // Track passability independently. A box turning into floor affects only regular enemies.
    for (size_t i = 0; i < terrain.size(); ++i) {
        const unsigned char key = open(i) | (safe(i) << 1) | (ghostOpen(i) << 2) | (ghostSafe(i) << 3);
        const auto diff = terrain[i] ^ key;
        regularChanged |= (diff & 3) != 0;
        ghostChanged |= (diff & 12) != 0;
        terrain[i] = key;
    }
    if (!regularChanged && !ghostChanged && player == chase.goal && facing == heading)
        return false;
    width = map.width;
    heading = facing;
    if (regularChanged || chase.goal != player)
        chase.build(map, {player}, safe);
    if (ghostChanged || ghost.goal != player)
        ghost.build(map, {player}, ghostSafe);

    // Look ahead only as far as the player can walk without hitting a wall.
    int ahead = player;
    for (int step = 0; step < 3; ++step) {
        int j = map.neighbor(ahead, facing);
        if (j < 0 || !safe(j))
            break;
        ahead = j;
    }
    if (regularChanged || ambush.goal != ahead)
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
    if (regularChanged || flank.goal != exit)
        flank.build(map, {exit}, safe);

    // Multi-source BFS routes endangered cells to the closest refuge.
    auto rebuildEscape = [&](Routes& routes, auto refuge, auto passable) {
        std::vector<int> starts;
        starts.reserve(terrain.size());
        for (int i = 0; i < int(terrain.size()); ++i)
            if (refuge(i))
                starts.push_back(i);
        routes.build(map, std::move(starts), passable);
    };
    if (regularChanged)
        rebuildEscape(escape, safe, open);
    if (ghostChanged)
        rebuildEscape(ghostEscape, ghostSafe, ghostOpen);
    return true;
}

bool SmartEnemy::canEnter(const BlastMap::Cell& c) const {
    return walkable(c.kind) || (behavior == Behavior::Ghost && c.kind == Kind::Box);
}

const Routes& SmartEnemy::route(const Navigation& nav, const BlastMap& map, int i) const {
    if (map.cells[i].kind == Kind::Bomb || Navigation::urgent(map.cells[i]))
        return behavior == Behavior::Ghost ? nav.ghostEscape : nav.escape;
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
    // Bombs cannot be transit cells. An enemy caught on one can still
    // leave via the neighboring cell with the shortest route to safety.
    if (map.cells[i].kind == Kind::Bomb) {
        int best = -1;
        for (auto d : {UP, DOWN, RIGHT, LEFT}) {
            int j = map.neighbor(i, d);
            if (j >= 0 && path.distance[j] >= 0 && (best < 0 || path.distance[j] < path.distance[best]))
                best = j;
        }
        if (best >= 0)
            return best;
    }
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
    return options[randomInt(random, 0, int(options.size()) - 1)];
}
