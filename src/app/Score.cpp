#include <cmath>
#include "app/Score.h"
#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"
#include <charconv>
#include <ctime>
#include <fstream>
#include <format>

namespace {
using C = sf::Color;
using P = sf::Vector2f;
using arcade::panel;
const C gold(255, 208, 64), white(246, 249, 255), sky(171, 198, 242), ink(9, 17, 36);
const sf::FloatRect save{200, 654, 600, 86}, skip{300, 776, 400, 54};
constexpr size_t limit = 12;

std::string formatted(size_t points) {
    auto digits = std::to_string(points);
    for (int i = int(digits.size()) - 3; i > 0; i -= 3)
        digits.insert(i, ",");
    return digits;
}

bool append(const sf::String& name, size_t points) {
    auto now = std::time(nullptr);
    auto date = std::localtime(&now);
    if (!date)
        return false;
    auto bytes = name.toUtf8();
    std::ofstream out("Text/score.txt", std::ios::app);
    out << std::format("\t\t\t{}/{}/{} {} - {}\n", date->tm_mday, date->tm_mon + 1, date->tm_year + 1900,
                       std::string(bytes.begin(), bytes.end()), points);
    out.close();
    return bool(out);
}

void trophy(sf::RenderTarget& t) {
    const C amber(242, 142, 23), light(255, 239, 149);
    for (float side : {-1.f, 1.f}) {
        sf::CircleShape handle(23);
        handle.setScale(1, 1.15f);
        handle.setPosition(477 + side * 39, 151);
        handle.setFillColor(C::Transparent);
        handle.setOutlineColor(amber);
        handle.setOutlineThickness(8);
        t.draw(handle);
        for (int i = 0; i < 2; i++) {
            float x = 500 + side * (108 + 55 * i), y = 176 + 16 * i, r = 18 - 7 * i;
            sf::Vertex star[] = {{{x, y - r}, light}, {{x + r * .3f, y - r * .25f}, gold},
                                 {{x + r, y}, gold},  {{x + r * .3f, y + r * .25f}, gold},
                                 {{x, y + r}, amber}, {{x - r * .3f, y + r * .25f}, gold},
                                 {{x - r, y}, gold},  {{x - r * .3f, y - r * .25f}, gold},
                                 {{x, y - r}, light}};
            t.draw(star, 9, sf::TriangleFan);
        }
    }
    panel(t, {491, 205, 18, 32}, 0, amber, gold);
    panel(t, {466, 231, 68, 12}, 5, light, amber);
    sf::Vertex bowl[] = {{{453, 142}, light}, {{547, 142}, gold}, {{539, 190}, amber},
                         {{520, 212}, amber}, {{480, 212}, gold}, {{461, 190}, gold}};
    t.draw(bowl, 6, sf::TriangleFan);
    panel(t, {448, 135, 104, 12}, 4, light, gold);
}

struct Entry {
    size_t points;
    bool won;
    sf::String name;
    bool failed = false;
    int pressed = 0;

    void draw(sf::RenderWindow& t) const {
        auto size = P(t.getSize());
        float scale = std::min(size.x / 940, size.y / 1000);
        auto extent = size / scale;
        t.setView(sf::View({500, 500}, extent));
        t.clear(ink);
        panel(t, {500 - extent.x / 2, 500 - extent.y / 2, extent.x, extent.y}, 0, {16, 32, 64},
              {4, 9, 22});
        auto text = [&](sf::String s, float x, float y, float h, C color, bool center = true) {
            arcade::label(t, scale, s, x, y, h, color, center);
        };
        panel(t, {108, 87, 784, 846}, 36, {5, 10, 23}, {4, 8, 18});
        panel(t, {108, 75, 784, 846}, 36, {94, 127, 189}, {40, 62, 104});
        panel(t, {111, 78, 778, 840}, 34, {31, 50, 90}, {12, 22, 47});
        if (won)
            trophy(t);
        else {
            sf::Sprite bomb(ResourceManager::getResource().getTexture("sprite_sheet"), {40, 64, 20, 20});
            bomb.setPosition(450, 136);
            bomb.setScale(5, 5);
            t.draw(bomb);
        }
        text(won ? "YOU WON!" : "GAME OVER", 500, 308, 70, won ? gold : white);
        text("FINAL SCORE", 500, 395, 22, sky);
        text(formatted(points), 500, 452, 56, white);
        text("PLAYER NAME", 200, 526, 21, sky, false);
        text(std::format("{} / {}", name.getSize(), limit), 760, 526, 20, sky);
        panel(t, {200, 554, 600, 76}, 9, gold, {227, 150, 38});
        panel(t, {203, 557, 594, 70}, 7, ink, ink);
        text(name.isEmpty() ? sf::String("Type your name") : name, 225, 592, 32,
             name.isEmpty() ? sky : white, false);
        if (t.hasFocus() && !name.isEmpty() && name.getSize() < limit) {
            sf::Text line(name, ResourceManager::getResource().getSideBarFont(),
                          std::max(1, int(std::round(32 * scale))));
            line.setLetterSpacing(1.08f);
            panel(t, {225 + line.findCharacterPos(name.getSize()).x / scale, 575, 3, 34}, 0, gold, gold);
        }
        bool ready = !name.isEmpty();
        auto button = save;
        if (pressed == 1)
            button.top += 4;
        panel(t, {200, 660, 600, 86}, 14, ink, ready ? C(182, 78, 13) : ink);
        panel(t, button, 14, ready ? C(255, 230, 106) : C(64, 86, 132),
              ready ? C(255, 169, 29) : C(39, 56, 92));
        text("SAVE SCORE", 500, button.top + 43, 32, ready ? ink : sky);
        text("Skip and return to menu", 500, 803, 24, pressed == 2 ? gold : white);
        text(failed ? "Save failed. Check file permissions and retry."
                    : "ENTER   Save      /      ESC   Skip",
             500, 868, 20, failed ? C(255, 148, 140) : sky);
        t.display();
    }
};
} // namespace

void enterScore(sf::RenderWindow& window, size_t points, bool won) {
    Entry entry{points, won, {}};
    auto hit = [&](int x, int y) {
        auto p = window.mapPixelToCoords({x, y});
        return save.contains(p) ? 1 : skip.contains(p) ? 2 : 0;
    };
    while (window.isOpen()) {
        entry.draw(window);
        sf::Event e;
        while (window.waitEvent(e)) {
            int action = 0;
            if (e.type == sf::Event::Closed) {
                window.close();
                return;
            }
            if (e.type == sf::Event::Resized || e.type == sf::Event::LostFocus ||
                e.type == sf::Event::GainedFocus) {
                entry.pressed = 0;
                break;
            }
            if (e.type == sf::Event::KeyPressed) {
                if (e.key.code == sf::Keyboard::Escape)
                    return;
                if (e.key.code == sf::Keyboard::Enter)
                    action = 1;
                if (e.key.code == sf::Keyboard::Backspace && !entry.name.isEmpty())
                    entry.name.erase(entry.name.getSize() - 1);
            } else if (e.type == sf::Event::TextEntered) {
                auto c = e.text.unicode;
                if (c >= 32 && (c < 127 || c >= 160) && c != 0x2028 && c != 0x2029 &&
                    entry.name.getSize() < limit && !(entry.name.isEmpty() && (c == 32 || c == 160)))
                    entry.name += c;
            } else if ((e.type == sf::Event::MouseButtonPressed ||
                        e.type == sf::Event::MouseButtonReleased) &&
                       e.mouseButton.button == sf::Mouse::Left) {
                int target = hit(e.mouseButton.x, e.mouseButton.y);
                if (e.type == sf::Event::MouseButtonPressed)
                    entry.pressed = target;
                else {
                    if (entry.pressed == target)
                        action = target;
                    entry.pressed = 0;
                }
            } else
                continue;
            if (action == 2)
                return;
            if (action == 1 && !entry.name.isEmpty()) {
                while (entry.name[entry.name.getSize() - 1] == ' ')
                    entry.name.erase(entry.name.getSize() - 1);
                if (append(entry.name, points))
                    return;
                entry.failed = true;
            }
            break;
        }
    }
}

std::string rankedScores() {
    std::ifstream in("Text/score.txt");
    std::vector<std::pair<size_t, std::string>> rows;
    for (std::string line; std::getline(in, line);) {
        auto pos = line.rfind(" - ");
        if (pos == std::string::npos)
            continue;
        size_t points;
        auto parsed = std::from_chars(line.data() + pos + 3, line.data() + line.size(), points);
        if (parsed.ec == std::errc{})
            rows.emplace_back(points, line);
    }
    std::stable_sort(rows.begin(), rows.end(), [](auto& a, auto& b) { return a.first > b.first; });
    std::string result;
    for (auto& row : rows)
        result += row.second + '\n';
    return result;
}
