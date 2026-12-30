#include "rendering/Hud.h"
#include "app/Buttons.h"
#include "gameplay/Brick.h"
#include "gameplay/Door.h"
#include "gameplay/Explosion.h"
#include "infrastructure/ResourceManager.h"
#include <format>

namespace {
using C = sf::Color;
using P = sf::Vector2f;
using arcade::panel;
const C ink(8, 15, 33), sky(163, 194, 238), white(246, 249, 255), gold(255, 207, 61),
    coral(255, 83, 106), mint(78, 248, 208), edge(71, 96, 143);

void canvas(sf::RenderTarget& t, const GameLayout& l) {
    float height = t.getSize().y / l.scale;
    t.setView(sf::View(sf::FloatRect{{0, (1000 - height) / 2}, {l.width, height}}));
}

void card(sf::RenderTarget& t, sf::FloatRect r) {
    panel(t, r, 15, edge, {37, 56, 95});
    panel(t, {{r.position.x + 2, r.position.y + 2}, {r.size.x - 4, r.size.y - 4}}, 14, {28, 43, 76},
          {15, 25, 51});
}

void box(sf::RenderTarget& t, sf::FloatRect r, C fill, float stroke = 0, C border = ink) {
    sf::RectangleShape shape({r.size.x, r.size.y});
    shape.setPosition({r.position.x, r.position.y});
    shape.setFillColor(fill);
    shape.setOutlineThickness(stroke);
    shape.setOutlineColor(border);
    t.draw(shape);
}

void dot(sf::RenderTarget& t, P p, float radius, C color) {
    sf::CircleShape shape(radius, 20);
    shape.setPosition(p - P(radius, radius));
    shape.setFillColor(color);
    shape.setOutlineThickness(2);
    shape.setOutlineColor(ink);
    t.draw(shape);
}

void sprite(const ResourceManager& resources, sf::RenderTarget& t, SpriteId id, P center, float height) {
    auto img = resources.sprite(id);
    const auto rect = img.getTextureRect();
    img.setOrigin({rect.size.x / 2.f, rect.size.y / 2.f});
    img.setPosition(center);
    img.setScale({height / rect.size.y, height / rect.size.y});
    t.draw(img);
}
} // namespace

void Hud::minimap(sf::RenderTarget& t, const Simulation& game, const GameLayout& l) {
    const auto map = l.map();
    const float s = map.size.x / l.world.x, unit = Grid::side * s;
    auto project = [&](P p) { return map.position + p * s; };
    box(t, map, ink, 2, edge);
    // Keep two triangles per cell. Empty cells are transparent.
    const auto& grid = game.grid();
    const auto tick = game.state().ticks;
    const auto vertices = size_t(grid.width()) * grid.height() * 6;
    auto refresh = [&](int i) {
        const auto& tile = grid.at(i);
        C c;
        switch (tile.kind()) {
        case TileKind::Floor:
            c = C::Transparent;
            break;
        case TileKind::Wall:
            c = {71, 94, 132};
            break;
        case TileKind::Box:
            c = {149, 119, 98};
            break;
        case TileKind::Door:
            c = mint;
            break;
        case TileKind::Pickup:
            c = {93, 184, 255};
            break;
        case TileKind::Flame:
            c = {255, 128, 38};
            break;
        case TileKind::Bomb:
            c = white;
            break;
        }
        auto p = project(tile.getPosition());
        int v = 6 * i;
        for (auto offset : {P(0, 0), P(unit, 0), P(unit, unit), P(0, 0), P(unit, unit), P(0, unit)})
            terrain[v++] = {p + offset, c};
    };
    if (cachedMap != map || terrain.getVertexCount() != vertices || tick - cachedTick > 1) {
        terrain.resize(vertices);
        for (int i = 0; i < grid.width() * grid.height(); ++i)
            refresh(i);
        cachedMap = map;
    } else if (tick != cachedTick) {
        for (int i : grid.changes())
            refresh(i);
    }
    cachedTick = tick;
    t.draw(terrain);
    const auto [x, y] = l.camera.position;
    const auto [w, h] = l.camera.size;
    box(t, {{map.position.x + x * s, map.position.y + y * s}, {w * s, h * s}}, {100, 171, 255, 26}, -2,
        sky);
    for (const auto& e : game.enemies())
        dot(t, project(e->collisionCenter()), 5, coral);
    dot(t, project(game.player().collisionCenter()), 7, gold);
}

void Hud::draw(const ResourceManager& resources, sf::RenderTarget& t, const Simulation& game,
               const GameLayout& l) {
    canvas(t, l);
    const auto& state = game.state();
    auto text = [&](const sf::String& str, float x, float y, float size, C color = white,
                    bool center = false) {
        arcade::label(resources.uiFont(), t, l.scale, str, x, y, size, color, center);
    };
    const float x = l.sidebar, a = l.left, w = x - a - 24;
    const float top = 552 - l.viewport.size.y / l.scale / 2;
    box(t, {{a, top}, {w, 2 * (552 - top)}}, C::Transparent, 3, edge);
    float cy = top - 64;
    card(t, {{a, cy - 40}, {w, 80}});
    panel(t, {{a + 2, cy - 38}, {170, 76}}, 14, {255, 228, 100}, {255, 169, 29});
    text(std::format("STAGE {:02}", state.stage), a + 87, cy, 26, ink, true);
    text("SCORE", a + 86 + w * .225f, cy - 16, 16, sky, true);
    text(std::format("{:06}", state.score), a + 86 + w * .225f, cy + 13, 30, white, true);
    int seconds = state.secondsLeft();
    sprite(resources, t, SpriteId::Timer, {a + w * .60f - 55, cy}, 42);
    text(std::format("{}:{:02}", seconds / 60, seconds % 60), a + w * .60f - 21, cy, 35,
         seconds <= 30 ? coral : gold);
    for (float frac : {.45f, .75f})
        box(t, {{a + w * frac, cy - 20}, {2, 40}}, edge);
    for (int i = 0; i < 3; ++i) {
        P p(a + w * .875f + (i - 1) * 50, cy);
        if (size_t(i) < state.lives)
            sprite(resources, t, SpriteId::Life, p, 45);
        else
            dot(t, p, 9, edge);
    }

    card(t, {{x, 24}, {328, 368}});
    text("STAGE MAP", x + 22, 58, 22);
    for (int i = 0; i < 3; ++i)
        panel(t, {{x + 260 + 16 * i, 51}, {10, 14}}, 4, gold, {255, 160, 27});
    minimap(t, game, l);
    dot(t, {x + 30, 300}, 7, gold);
    text("You", x + 47, 300, 19);
    dot(t, {x + 149, 300}, 5, coral);
    text(std::format("Enemies  {:02}", game.enemies().size()), x + 165, 300, 19);
    box(t, {{x + 20, 325}, {288, 2}}, edge);
    text(game.enemies().empty() ? "Find the exit" : "Clear all enemies", x + 164, 357, 21,
         game.enemies().empty() ? mint : sky, true);

    card(t, {{x, 410}, {328, 326}});
    text("POWER-UPS", x + 22, 445, 22);
    constexpr const char* names[] = {"Blast range", "Extra bomb", "Speed", "Brick pass"};
    for (int i = 0; i < 4; ++i) {
        bool active = state.upgrades[i];
        float y = 502 + 62 * i;
        panel(t, {{x + 18, y - 26}, {292, 52}}, 7, ink, {13, 22, 45});
        constexpr SpriteId on[] = {SpriteId::Range, SpriteId::Capacity, SpriteId::Speed,
                                   SpriteId::PassBoxes};
        constexpr SpriteId off[] = {SpriteId::RangeOff, SpriteId::CapacityOff, SpriteId::SpeedOff,
                                    SpriteId::PassBoxesOff};
        sprite(resources, t, active ? on[i] : off[i], {x + 48, y}, 36);
        text(names[i], x + 82, y, 20, active ? white : sky);
        box(t, {{x + 282, y - 5}, {10, 10}}, active ? gold : edge);
    }

    card(t, {{x, 754}, {328, 222}});
    text("CONTROLS", x + 22, 789, 22);
    auto key = [&](const char* binding, const char* action, float y) {
        panel(t, {{x + 22, y - 16}, {88, 32}}, 5, edge, {49, 69, 109});
        text(binding, x + 66, y, 16, white, true);
        text(action, x + 130, y, 20, sky);
    };
    key("ARROWS", "Move", 830);
    key("X", "Drop bomb", 870);
    key("SPACE", state.paused ? "Resume" : "Pause", 910);
    key("ESC", "Menu", 950);
    if (state.paused) {
        box(t, {{a, top}, {w, 2 * (552 - top)}}, {4, 10, 24, 165});
        card(t, {{a + w / 2 - 206, 473}, {412, 158}});
        text("PAUSED", a + w / 2, 530, 47, gold, true);
        text("Press SPACE to resume", a + w / 2, 590, 21, white, true);
    }
}

void Hud::title(const ResourceManager& resources, sf::RenderWindow& t, const GameLayout& l,
                const Simulation& game) {
    t.clear({6, 12, 28});
    canvas(t, l);
    const auto& stage = game.stageInfo();
    const float center = l.width / 2;
    card(t, {{center - 320, 375}, {640, 250}});
    arcade::label(resources.uiFont(), t, l.scale,
                  std::format("{} {:02} / {:02}", game.practicing() ? "PRACTICE" : "STAGE",
                              game.state().stage, game.stageCount()),
                  center, 430, 26, sky, true);
    arcade::label(resources.uiFont(), t, l.scale, stage.name, center, 497, 60, gold, true);
    arcade::label(resources.uiFont(), t, l.scale, stage.difficulty, center, 567, 30, white, true);
    t.display();
    sf::sleep(sf::seconds(2.f));
}
