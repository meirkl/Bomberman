#include "app/Executable.h"
#include "core/Utilities.h"
#include "infrastructure/ResourceManager.h"

namespace {
using C = sf::Color;
using arcade::panel;
const C white(245, 249, 255), gold(255, 207, 61), sky(179, 203, 239), ink(8, 16, 35), edge(64, 89, 135);

struct Entry {
    SpriteId frame;
    const char* name;
    const char* effect;
};

const Entry pickups[] = {
    {SpriteId::Range, "Blast range", "Flames reach one tile farther."},
    {SpriteId::Capacity, "Extra bomb", "Place one more bomb at a time."},
    {SpriteId::Speed, "Speed", "Move faster through the maze."},
    {SpriteId::PassBoxes, "Brick pass", "Walk through breakable boxes."},
    {SpriteId::Heart, "Heart", "Recover a life, up to three."},
    {SpriteId::Clock, "Ice cream", "Restore the full stage timer."},
};
const Entry arena[] = {
    {SpriteId::Wall, "Solid walls", "Hide behind them to block flames."},
    {SpriteId::Box, "Boxes", "Blow them up to open new paths."},
    {SpriteId::ExitIcon, "Exit", "Walk through to finish the stage."},
    {SpriteId::Timer, "Timer", "More enemies arrive when time runs out."},
};

void card(sf::RenderTarget& t, float x, float y, float width, float height) {
    panel(t, {{x, y}, {width, height}}, 18, edge, {35, 54, 92});
    panel(t, {{x + 2, y + 2}, {width - 4, height - 4}}, 17, {26, 42, 77}, {13, 23, 49});
}

void guide(const ResourceManager& resources, sf::RenderTarget& t, sf::Vector2f size) {
    const float scale = MenuLayout(size.x, size.y).scale;
    auto canvas = size / scale;
    t.setView(sf::View(sf::Vector2f(800, 500), canvas));
    panel(t, {{800 - canvas.x / 2, 500 - canvas.y / 2}, {canvas.x, canvas.y}}, 0, {12, 25, 51},
          {5, 10, 23});
    auto text = [&](const char* value, float x, float y, float height, C color = white,
                    bool center = false) {
        arcade::label(resources.uiFont(), t, scale, value, x, y, height, color, center);
    };
    auto icon = [&](SpriteId id, float x, float y, float height) {
        auto sprite = resources.sprite(id);
        const auto frame = sprite.getTextureRect();
        sprite.setScale({height / frame.size.y, height / frame.size.y});
        sprite.setOrigin({frame.size.x / 2.f, frame.size.y / 2.f});
        sprite.setPosition({x, y});
        t.draw(sprite);
    };
    text("HOW TO PLAY", 800, 66, 58, gold, true);
    text("Defeat every enemy to reveal the exit. Touching an enemy or flame costs a life.", 800, 136, 27,
         white, true);
    card(t, 48, 188, 1504, 104);
    auto key = [&](float x, float w, const char* label, const char* action) {
        panel(t, {{x, 217}, {w, 50}}, 8, edge, {39, 56, 91});
        panel(t, {{x + 2, 219}, {w - 4, 45}}, 7, ink, {20, 32, 58});
        text(label, x + w / 2, 241, 22, gold, true);
        text(action, x + w + 20, 240, 26);
    };
    key(102, 166, "ARROWS", "Move");
    key(475, 58, "X", "Drop bomb");
    key(798, 126, "SPACE", "Pause / resume");
    key(1254, 84, "ESC", "Menu");
    for (float x : {415, 740, 1196})
        panel(t, {{x, 218}, {2, 44}}, 0, edge, edge);

    auto section = [&](float x, const char* title) {
        card(t, x, 320, 738, 644);
        panel(t, {{x + 34, 352}, {7, 30}}, 0, gold, {255, 162, 30});
        text(title, x + 58, 367, 30);
        panel(t, {{x + 34, 406}, {670, 2}}, 0, edge, edge);
    };
    section(48, "IN THE MAZE");
    section(814, "POWER-UPS");
    auto row = [&](const Entry& e, float x, float y) {
        panel(t, {{x, y - 34}, {68, 68}}, 8, ink, {10, 19, 39});
        icon(e.frame, x + 34, y, 48);
        text(e.name, x + 90, y - 16, 26);
        text(e.effect, x + 90, y + 17, 23, sky);
    };
    // A one-tile blast reaches in four directions, leaving the diagonal safe.
    panel(t, {{82, 429}, {670, 164}}, 12, ink, {11, 21, 44});
    icon(SpriteId::Bomb, 165, 511, 48);
    icon(SpriteId::FlameUp, 165, 467, 44);
    icon(SpriteId::FlameDown, 165, 555, 44);
    icon(SpriteId::FlameLeft, 121, 511, 44);
    icon(SpriteId::FlameRight, 209, 511, 44);
    icon(SpriteId::Idle, 211, 464, 54);
    text("Turn a corner", 264, 467, 28, gold);
    text("Bombs explode in a cross after", 264, 511, 23, white);
    text("three seconds. A nearby blast", 264, 542, 23, white);
    text("can set one off sooner.", 264, 573, 23, white);
    float y = 646;
    for (const auto& entry : arena) {
        row(entry, 82, y);
        y += 84;
    }
    text("Look for pickups where bombs exploded.", 848, 448, 23, sky);
    y = 520;
    for (const auto& entry : pickups) {
        row(entry, 848, y);
        y += 78;
    }
}
} // namespace

void Instructions::run() {
    showUntilBack([&](sf::Vector2f size) { guide(resources, m_window, size); });
}
