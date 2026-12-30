#include <cmath>
#include "app/Score.h"
#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"
#include "app/Executable.h"
#include "infrastructure/ScoreRepository.h"
#include "core/Session.h"
#include <ctime>
#include <iostream>
#include <format>

namespace {
using C = sf::Color;
using P = sf::Vector2f;
using arcade::panel;
const C gold(255, 208, 64), white(246, 249, 255), sky(171, 198, 242), ink(9, 17, 36);
const sf::FloatRect save{{200, 654}, {600, 86}}, skip{{300, 776}, {400, 54}};
constexpr size_t limit = 12;

std::string formatted(size_t points) {
    auto digits = std::to_string(points);
    for (int i = int(digits.size()) - 3; i > 0; i -= 3)
        digits.insert(i, ",");
    return digits;
}

bool append(const sf::String& name, const Session& session, bool won) try {
    auto now = std::time(nullptr);
    auto date = std::localtime(&now);
    if (!date)
        return false;
    auto bytes = name.toUtf8();
    ScoreRepository().save(
        {std::format("{}/{}/{}", date->tm_mday, date->tm_mon + 1, date->tm_year + 1900),
         std::string(bytes.begin(), bytes.end()), session.score,
         RunStats{session.stage, session.ticks, won}});
    return true;
} catch (const std::exception& e) {
    std::cerr << "Cannot save score: " << e.what() << '\n';
    return false;
}

void trophy(sf::RenderTarget& t) {
    const C amber(242, 142, 23), light(255, 239, 149);
    for (float side : {-1.f, 1.f}) {
        sf::CircleShape handle(23);
        handle.setScale({1, 1.15f});
        handle.setPosition({477 + side * 39, 151});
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
            t.draw(star, 9, sf::PrimitiveType::TriangleFan);
        }
    }
    panel(t, {{491, 205}, {18, 32}}, 0, amber, gold);
    panel(t, {{466, 231}, {68, 12}}, 5, light, amber);
    sf::Vertex bowl[] = {{{453, 142}, light}, {{547, 142}, gold}, {{539, 190}, amber},
                         {{520, 212}, amber}, {{480, 212}, gold}, {{461, 190}, gold}};
    t.draw(bowl, 6, sf::PrimitiveType::TriangleFan);
    panel(t, {{448, 135}, {104, 12}}, 4, light, gold);
}

struct Entry {
    size_t points;
    bool won;
    sf::String name;
    bool failed = false;
    int pressed = 0;

    void draw(const ResourceManager& resources, sf::RenderWindow& t) const {
        auto size = P(t.getSize());
        float scale = std::min(size.x / 940, size.y / 1000);
        auto extent = size / scale;
        t.setView(sf::View({500, 500}, extent));
        t.clear(ink);
        panel(t, {{500 - extent.x / 2, 500 - extent.y / 2}, {extent.x, extent.y}}, 0, {16, 32, 64},
              {4, 9, 22});
        auto text = [&](sf::String s, float x, float y, float h, C color, bool center = true) {
            arcade::label(resources.uiFont(), t, scale, s, x, y, h, color, center);
        };
        panel(t, {{108, 87}, {784, 846}}, 36, {5, 10, 23}, {4, 8, 18});
        panel(t, {{108, 75}, {784, 846}}, 36, {94, 127, 189}, {40, 62, 104});
        panel(t, {{111, 78}, {778, 840}}, 34, {31, 50, 90}, {12, 22, 47});
        if (won)
            trophy(t);
        else {
            auto bomb = resources.sprite(SpriteId::BombIcon);
            bomb.setPosition({450, 136});
            bomb.setScale({100.f / bomb.getTextureRect().size.x, 100.f / bomb.getTextureRect().size.y});
            t.draw(bomb);
        }
        text(won ? "YOU WON!" : "GAME OVER", 500, 308, 70, won ? gold : white);
        text("FINAL SCORE", 500, 395, 22, sky);
        text(formatted(points), 500, 452, 56, white);
        text("PLAYER NAME", 200, 526, 21, sky, false);
        text(std::format("{} / {}", name.getSize(), limit), 760, 526, 20, sky);
        panel(t, {{200, 554}, {600, 76}}, 9, gold, {227, 150, 38});
        panel(t, {{203, 557}, {594, 70}}, 7, ink, ink);
        text(name.isEmpty() ? sf::String("Type your name") : name, 225, 592, 32,
             name.isEmpty() ? sky : white, false);
        if (t.hasFocus() && !name.isEmpty() && name.getSize() < limit) {
            sf::Text line(resources.uiFont(), name, std::max(1, int(std::round(32 * scale))));
            line.setLetterSpacing(1.08f);
            const auto bounds = line.getLocalBounds();
            float end = bounds.size.x;
            for (const auto& glyph : line.getShapedGlyphs())
                end = std::max(end, glyph.position.x + glyph.glyph.advance - bounds.position.x);
            panel(t, {{225 + end / scale, 575}, {3, 34}}, 0, gold, gold);
        }
        bool ready = !name.isEmpty();
        auto button = save;
        if (pressed == 1)
            button.position.y += 4;
        panel(t, {{200, 660}, {600, 86}}, 14, ink, ready ? C(182, 78, 13) : ink);
        panel(t, button, 14, ready ? C(255, 230, 106) : C(64, 86, 132),
              ready ? C(255, 169, 29) : C(39, 56, 92));
        text("SAVE SCORE", 500, button.position.y + 43, 32, ready ? ink : sky);
        text("Skip and return to menu", 500, 803, 24, pressed == 2 ? gold : white);
        text(failed ? "Save failed. Press Enter to retry." : "ENTER   Save      /      ESC   Skip", 500,
             868, 20, failed ? C(255, 148, 140) : sky);
        t.display();
    }
};
} // namespace

void enterScore(const ResourceManager& resources, sf::RenderWindow& window, const Session& session,
                bool won) {
    Entry entry{session.score, won, {}};
    auto hit = [&](int x, int y) {
        auto p = window.mapPixelToCoords({x, y});
        return save.contains(p) ? 1 : skip.contains(p) ? 2 : 0;
    };
    while (window.isOpen()) {
        entry.draw(resources, window);
        while (auto event = window.waitEvent()) {
            const auto& e = *event;
            int action = 0;
            if (e.is<sf::Event::Closed>()) {
                window.close();
                return;
            }
            if (e.is<sf::Event::Resized>() || e.is<sf::Event::FocusLost>() ||
                e.is<sf::Event::FocusGained>()) {
                entry.pressed = 0;
                break;
            }
            if (auto keyEvent = e.getIf<sf::Event::KeyPressed>()) {
                if (keyEvent->code == sf::Keyboard::Key::Escape)
                    return;
                if (keyEvent->code == sf::Keyboard::Key::Enter)
                    action = 1;
                if (keyEvent->code == sf::Keyboard::Key::Backspace && !entry.name.isEmpty())
                    entry.name.erase(entry.name.getSize() - 1);
            } else if (auto inputText = e.getIf<sf::Event::TextEntered>()) {
                auto c = inputText->unicode;
                if (c >= 32 && (c < 127 || c >= 160) && c != 0x2028 && c != 0x2029 &&
                    entry.name.getSize() < limit && !(entry.name.isEmpty() && (c == 32 || c == 160)))
                    entry.name += c;
            } else if (auto press = e.getIf<sf::Event::MouseButtonPressed>();
                       press && press->button == sf::Mouse::Button::Left) {
                entry.pressed = hit(press->position.x, press->position.y);
            } else if (auto release = e.getIf<sf::Event::MouseButtonReleased>();
                       release && release->button == sf::Mouse::Button::Left) {
                int target = hit(release->position.x, release->position.y);
                if (entry.pressed == target)
                    action = target;
                entry.pressed = 0;
            } else
                continue;
            if (action == 2)
                return;
            if (action == 1 && !entry.name.isEmpty()) {
                while (entry.name[entry.name.getSize() - 1] == ' ')
                    entry.name.erase(entry.name.getSize() - 1);
                if (append(entry.name, session, won))
                    return;
                entry.failed = true;
            }
            break;
        }
    }
}

namespace {
constexpr size_t perPage = 6;

void leaderboard(const ResourceManager& resources, sf::RenderTarget& t, P size,
                 const std::vector<ScoreRow>& rows, size_t page, size_t pages, bool failed) {
    const float scale = std::min(size.x / 1380, size.y / 1000);
    const auto extent = size / scale;
    // Offset the results trophy into the header.
    t.setView(sf::View({500, 590}, extent));
    panel(t, {{500 - extent.x / 2, 590 - extent.y / 2}, {extent.x, extent.y}}, 0, {16, 32, 64},
          {4, 9, 22});
    trophy(t);
    t.setView(sf::View({690, 500}, extent));
    auto text = [&](const sf::String& s, float x, float y, float h, C c, bool center = true) {
        arcade::label(resources.uiFont(), t, scale, s, x, y, h, c, center);
    };
    text("HIGH SCORES", 690, 218, 64, gold);
    if (rows.empty()) {
        text(failed ? "Could not load scores" : "No scores yet", 690, 490, 43, white);
        text(failed ? "Return to the menu and try again."
                    : "Save your score after a game to appear here.",
             690, 558, 27, sky);
        return;
    }
    const size_t first = page * perPage;
    const size_t count = rows.size();
    const float height = 108 + 86 * count;
    panel(t, {{90, 298}, {1200, height}}, 30, ink, {3, 7, 17});
    panel(t, {{90, 288}, {1200, height}}, 30, {89, 121, 179}, {39, 62, 106});
    panel(t, {{93, 291}, {1194, height - 6}}, 28, {29, 48, 86}, {12, 22, 47});
    text("RANK", 198, 333, 22, sky);
    text("PLAYER", 298, 333, 22, sky, false);
    text("DATE", 842, 333, 22, sky);
    text("SCORE", 1128, 333, 22, sky);
    const C medals[] = {gold, {201, 222, 250}, {255, 166, 108}};
    for (size_t i = 0; i < count; ++i) {
        const auto& row = rows[i];
        const float y = 411 + 86 * i;
        const auto rank = first + i;
        const C accent = rank < 3 ? medals[rank] : sky;
        if (rank == 0) {
            panel(t, {{118, y - 39}, {1144, 78}}, 13, gold, {237, 149, 32});
            panel(t, {{121, y - 36}, {1138, 72}}, 11, {62, 58, 60}, {38, 35, 45});
        } else
            panel(t, {{118, y - 39}, {1144, 78}}, 13, {26, 43, 78}, {19, 33, 63});
        if (rank < 3)
            panel(t, {{165, y - 26}, {66, 52}}, 11, accent, medals[rank]);
        text(std::to_string(rank + 1), 198, y, 29, rank < 3 ? ink : sky);
        auto name = sf::String::fromUtf8(row.name.begin(), row.name.end());
        if (name.getSize() > 18)
            name = name.substring(0, 17) + "…";
        text(name, 298, y, name.getSize() > 12 ? 23 : 31, white, false);
        text(row.date, 842, y, 25, sky);
        auto points = formatted(row.points);
        text(points, 1128, y, std::min(34.f, 365.f / points.size()), rank == 0 ? gold : white);
    }
    if (pages > 1)
        text(std::format("Page {} of {}      /      Arrow keys or scroll", page + 1, pages), 690, 953,
             23, sky);
    else
        text(count == 1 ? "1 saved score" : std::format("{} saved scores", count), 690, 335 + height, 23,
             sky);
}
} // namespace

void HighScore::run() {
    std::vector<ScoreRow> rows;
    bool failed = false;
    size_t page = 0, pages = 0;
    std::optional<ScoreRepository> scores;
    auto load = [&] {
        try {
            if (!scores) {
                scores.emplace();
                pages = (scores->count() + perPage - 1) / perPage;
            }
            rows = scores->ranked(perPage, page * perPage);
        } catch (const std::exception& e) {
            std::cerr << "Cannot load scores: " << e.what() << '\n';
            rows.clear();
            pages = page = 0;
            failed = true;
        }
    };
    load();
    showUntilBack([&](P size) { leaderboard(resources, m_window, size, rows, page, pages, failed); },
                  [&](const sf::Event& e) {
                      int direction = 0;
                      if (auto wheel = e.getIf<sf::Event::MouseWheelScrolled>())
                          direction = wheel->delta < 0 ? 1 : -1;
                      if (auto keyEvent = e.getIf<sf::Event::KeyPressed>()) {
                          using K = sf::Keyboard::Key;
                          if (keyEvent->code == K::Right || keyEvent->code == K::Down ||
                              keyEvent->code == K::PageDown)
                              direction = 1;
                          if (keyEvent->code == K::Left || keyEvent->code == K::Up ||
                              keyEvent->code == K::PageUp)
                              direction = -1;
                      }
                      if (direction > 0 && page + 1 < pages)
                          ++page;
                      else if (direction < 0 && page > 0)
                          --page;
                      else
                          return false;
                      load();
                      return true;
                  });
}
