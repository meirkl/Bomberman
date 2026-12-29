#pragma once
#include "core/Tile.h"
#include <vector>

struct Position {
    int x, y;
    auto operator<=>(const Position&) const = default;
};

class Grid {
    std::vector<Tile> cells;
    int columns = 0;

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
    void append(std::unique_ptr<StaticObject> obj) {
        int i = int(cells.size());
        cells.emplace_back(sf::FloatRect{(i % columns) * side, (i / columns) * side, side, side},
                           std::move(obj));
    }
};
