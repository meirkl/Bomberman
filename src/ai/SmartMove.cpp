#include "ai/SmartMove.h"

sf::Vector2f SmartMove::nextStep(const Navigation& nav, const BlastMap& map, int cell,
                                 sf::Vector2f center, float tileSize, float step) {
    if (cell < 0 || cell >= int(map.cells.size()))
        return {};
    auto point = [&](int i) {
        return sf::Vector2f((i % map.width + .5f) * tileSize, (i / map.width + .5f) * tileSize);
    };
    // Recheck an in-flight move when the blast forecast changes.
    const bool fleeing = Navigation::urgent(map.cells[cell]);
    const int escape = fleeing ? route(nav, map, cell).next[cell] : -1;
    if ((escape >= 0 && destination != cell && destination != escape) || destination < 0 ||
        destination >= int(map.cells.size()) || !canEnter(map.cells[destination]) ||
        center == point(destination) || (Navigation::urgent(map.cells[destination]) && !fleeing)) {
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
