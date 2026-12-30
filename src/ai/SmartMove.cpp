#include "ai/SmartMove.h"
#include <cmath>

// Search only the threatened area. Each edge costs one tile of travel. Earlier
// arrivals dominate later ones until the first blast. Once all flames on a
// cell expire it is a refuge, so waiting only needs a terminal edge.
int SmartMove::timedEscape(const BlastMap& map, int cell, float tileSize, float step,
                           float halfBody) const {
    if (cell < 0 || cell >= int(map.cells.size()) || step <= 0 || tileSize <= 0 ||
        step * BlastMap::safe() < tileSize)
        return -1;
    struct State {
        int tile, arrival, first;
    };
    const int travel = int(std::ceil(tileSize / step));
    const int leave = int(std::ceil((tileSize / 2 + halfBody) / step));
    std::vector<State> queue{{cell, 0, cell}};
    std::vector<bool> seen(map.cells.size());
    seen[cell] = true;
    int bestTime = BlastMap::safe(), best = -1;
    for (size_t n = 0; n < queue.size(); ++n) {
        const auto [from, arrival, first] = queue[n];
        if (arrival + travel >= bestTime)
            break;
        const int deadline = map.cells[from].ticks;
        if (arrival + leave > deadline)
            continue;
        for (auto dir : {UP, DOWN, RIGHT, LEFT}) {
            const int j = map.neighbor(from, dir);
            if (j < 0 || j == cell)
                continue;
            const auto& next = map.cells[j];
            const int hop = from == cell ? j : first;
            if (canEnter(next) && next.ticks == BlastMap::safe())
                return hop;
            // Never enter a live flame. Wait on the current tile if there is
            // enough time to clear it after the adjacent fire burns out.
            const int departure = std::max(arrival, next.clearAt);
            if (next.clearAt > 0 && departure + leave <= deadline && departure + travel < bestTime) {
                bestTime = departure + travel;
                best = from == cell ? cell : hop;
            }
            if (!seen[j] && canEnter(next) && arrival + travel + leave <= next.ticks) {
                seen[j] = true;
                queue.push_back({j, arrival + travel, hop});
            }
        }
    }
    return best;
}

sf::Vector2f SmartMove::nextStep(const Navigation& nav, const BlastMap& map, int cell,
                                 sf::Vector2f center, float tileSize, float step, float halfBody) {
    if (step <= 0 || cell < 0 || cell >= int(map.cells.size()))
        return {};
    auto point = [&](int i) {
        return sf::Vector2f((i % map.width + .5f) * tileSize, (i / map.width + .5f) * tileSize);
    };
    // Recheck an in-flight move when the blast forecast changes.
    const bool fleeing = Navigation::urgent(map.cells[cell]);
    const bool atCenter = center == point(cell);
    if (!fleeing)
        escapeFrom = -1;
    if (fleeing && atCenter) {
        escapeFrom = cell;
        // If no route beats the fuse, still try the nearest exit.
        destination = timedEscape(map, cell, tileSize, step, halfBody);
        if (destination < 0)
            destination = choose(nav, map, cell);
        if (destination != cell)
            previous = cell;
    } else if (destination < 0 || destination >= int(map.cells.size()) ||
               !canEnter(map.cells[destination]) || center == point(destination) ||
               (fleeing && escapeFrom != cell && destination != cell &&
                route(nav, map, cell).next[cell] != destination) ||
               (Navigation::urgent(map.cells[destination]) && !fleeing)) {
        // Finish centering before taking a perpendicular turn.
        destination = center == point(cell) ? choose(nav, map, cell) : cell;
        if (destination != cell)
            previous = cell;
    }
    const auto delta = point(destination) - center;
    auto clamp = [step](float d) { return std::max(-step, std::min(step, d)); };
    if (delta.x != 0.f)
        return {clamp(delta.x), 0.f};
    return {0.f, clamp(delta.y)};
}
