#pragma once
#include "core/Tile.h"
#include <vector>
#include <set>

struct Position {
    int x, y;
    auto operator<=>(const Position&) const = default;
};

class Grid {
    std::vector<Tile> cells;
    int columns = 0;
    std::set<int> active;
    std::vector<int> changed;
    static bool needsUpdate(TileKind kind) {
        return kind == TileKind::Bomb || kind == TileKind::Flame || kind == TileKind::Pickup;
    }

  public:
    static constexpr float side = 24.f * SCALE;
    explicit Grid(int width = 0) : columns(width) {}
    int width() const { return columns; }
    int height() const { return columns ? int(cells.size()) / columns : 0; }
    bool contains(Position p) const { return p.x >= 0 && p.y >= 0 && p.x < width() && p.y < height(); }
    int index(sf::Vector2f p) const {
        Position pos{int(p.x / side), int(p.y / side)};
        return p.x >= 0 && p.y >= 0 && contains(pos) ? pos.y * width() + pos.x : -1;
    }
    Tile* find(sf::Vector2f p) {
        int i = index(p);
        return i < 0 ? nullptr : &cells[i];
    }
    Tile& at(int i) { return cells.at(i); }
    const Tile& at(int i) const { return cells.at(i); }
    auto begin() { return cells.begin(); }
    auto end() { return cells.end(); }
    auto begin() const { return cells.begin(); }
    auto end() const { return cells.end(); }
    void beginTick() { changed.clear(); }
    const auto& changes() const { return changed; }
    const auto& activeTiles() const { return active; }
    void set(int i, std::unique_ptr<StaticObject> obj) {
        auto& tile = at(i);
        if (tile.kind() == TileKind::Wall)
            return;
        tile.m_staticObject = std::move(obj);
        if (needsUpdate(tile.kind()))
            active.insert(i);
        else
            active.erase(i);
        changed.push_back(i);
    }
    void update(std::mt19937& random) {
        // Stable board order keeps simultaneous pickup rolls reproducible.
        for (auto it = active.begin(); it != active.end();) {
            auto& tile = at(*it);
            auto before = tile.kind();
            tile.update(random);
            if (tile.kind() != before)
                changed.push_back(*it);
            if (needsUpdate(tile.kind()))
                ++it;
            else
                it = active.erase(it);
        }
    }
    void append(std::unique_ptr<StaticObject> obj) {
        int i = int(cells.size());
        cells.emplace_back(sf::FloatRect{{(i % columns) * side, (i / columns) * side}, {side, side}},
                           std::move(obj));
        if (needsUpdate(cells.back().kind()))
            active.insert(i);
    }
};
