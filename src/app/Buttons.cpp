#include "app/Buttons.h"
#include "infrastructure/ResourceManager.h"
#include <cmath>
#include <format>

namespace arcade {
namespace {
using C = sf::Color;
using P = sf::Vector2f;
const C white(246, 249, 255), ink(14, 20, 43), sky(163, 194, 238);

C blend(C a, C b, float amount) {
    auto mix = [amount](int x, int y) { return std::uint8_t(std::lerp(float(x), float(y), amount)); };
    return {mix(a.r, b.r), mix(a.g, b.g), mix(a.b, b.b), mix(a.a, b.a)};
}

void shade(sf::RenderTarget& t, sf::FloatRect r, C start, C end, bool vertical = false) {
    const auto [x, y] = r.position;
    const auto [w, h] = r.size;
    sf::Vertex v[] = {{{x, y}, start},
                      {{x + w, y}, vertical ? start : end},
                      {{x + w, y + h}, end},
                      {{x, y + h}, vertical ? end : start}};
    t.draw(v, 4, sf::PrimitiveType::TriangleFan);
}

} // namespace
void panel(sf::RenderTarget& t, sf::FloatRect r, float cut, C top, C bottom) {
    const auto [x, y] = r.position;
    const auto [w, h] = r.size;
    sf::Vertex v[] = {{{x + cut, y}, top},
                      {{x + w, y}, top},
                      {{x + w, y + h - cut}, bottom},
                      {{x + w - cut, y + h}, bottom},
                      {{x, y + h}, bottom},
                      {{x, y + cut}, top}};
    t.draw(v, 6, sf::PrimitiveType::TriangleFan);
}

namespace {
void icon(sf::RenderTarget& t, Action id, P pos, C color) {
    auto line = [&](P a, P b, float thickness = 3.2f) {
        auto d = b - a;
        sf::RectangleShape bar({std::hypot(d.x, d.y) + 1, thickness});
        bar.setOrigin({.5f, thickness / 2});
        bar.setPosition(pos + a);
        bar.setRotation(sf::radians(std::atan2(d.y, d.x)));
        bar.setFillColor(color);
        t.draw(bar);
    };
    auto path = [&](std::initializer_list<P> pts) {
        for (auto it = pts.begin() + 1; it != pts.end(); ++it)
            line(it[-1], *it);
    };
    switch (id) {
    case Play: {
        sf::Vertex v[] = {
            {pos + P(-10, -15), color}, {pos + P(15, 0), color}, {pos + P(-10, 15), color}};
        t.draw(v, 3, sf::PrimitiveType::Triangles);
        break;
    }
    case Continue:
        for (float x : {-12.f, 1.f})
            path({{x, -12}, {x + 12, 0}, {x, 12}});
        break;
    case Levels:
        for (float x : {-14.f, 3.f})
            for (float y : {-14.f, 3.f})
                path({{x, y}, {x + 10, y}, {x + 10, y + 10}, {x, y + 10}, {x, y}});
        break;
    case Scores:
        path({{-10, -13}, {10, -13}, {9, -2}, {5, 4}, {0, 6}, {-5, 4}, {-9, -2}, {-10, -13}});
        for (float s : {-1.f, 1.f})
            path({{10 * s, -10}, {16 * s, -10}, {15 * s, -4}, {8 * s, 0}});
        line({0, 6}, {0, 14});
        line({-8, 14}, {8, 14});
        break;
    case Help:
        for (float s : {-1.f, 1.f})
            path({{0, -9}, {7 * s, -12}, {15 * s, -12}, {15 * s, 10}, {7 * s, 10}, {0, 13}, {0, -9}});
        break;
    case Quit:
        for (int i = 0; i < 32; i++) {
            auto pt = [](int n) {
                float a = .85f + n * (6.283185f - 1.7f) / 32;
                return P(13 * std::sin(a), 1 - 13 * std::cos(a));
            };
            line(pt(i), pt(i + 1));
        }
        line({0, -16}, {0, -1});
        break;
    case Back:
        path({{0, -12}, {-12, 0}, {0, 12}});
        line({-12, 0}, {15, 0});
        break;
    }
}
} // namespace

void artwork(sf::RenderTarget& t, const sf::Texture& art, const MenuLayout& l) {
    const float end = l.streakEnd(), right = std::min(l.width, end + 730.f);
    auto strip = [&](float a, float b, float u, float v) {
        sf::Vertex vertices[] = {{{a, 0}, white, {u, 0}},
                                 {{b, 0}, white, {v, 0}},
                                 {{b, 1000}, white, {v, 1000}},
                                 {{a, 1000}, white, {u, 1000}}};
        t.draw(vertices, 4, sf::PrimitiveType::TriangleFan, &art);
    };
    strip(0, 840, 0, 840);
    strip(840, end, 840, 1190);
    strip(end, right, 1190, 1190 + right - end);
    // Fade the streaks below the wordmark to give the labels a quiet backdrop.
    const C navy(6, 12, 28), clear(6, 12, 28, 0);
    sf::VertexArray veil(sf::PrimitiveType::TriangleStrip);
    for (int i = 0; i <= 24; ++i) {
        float ratio = i / 24.f;
        float x = l.column - 640 + 545 * ratio;
        veil.append({{x, 267}, blend(clear, navy, 0.10f * ratio)});
        veil.append({{x, 442}, blend(clear, navy, 0.90f * ratio)});
    }
    t.draw(veil);
    const float left = l.column - 640, split = l.column - 95;
    auto light = blend(clear, navy, .1f), dark = blend(clear, navy, .9f);
    shade(t, {{left, 0}, {545, 267}}, clear, light);
    shade(t, {{left, 442}, {545, 558}}, clear, dark);
    shade(t, {{split, 0}, {l.width - split, 267}}, light, light);
    shade(t, {{split, 267}, {l.width - split, 175}}, light, dark, true);
    shade(t, {{split, 442}, {l.width - split, 558}}, dark, dark);
    shade(t, {{right - 100, 0}, {100, 1000}}, clear, navy);
}

void label(const sf::Font& font, sf::RenderTarget& t, const MenuLayout& l, const sf::String& s, float x,
           float y, float height, C color, bool centered) {
    label(font, t, l.scale, s, x, y, height, color, centered);
}
void label(const sf::Font& font, sf::RenderTarget& t, float scale, const sf::String& s, float x, float y,
           float height, C color, bool centered) {
    sf::Text text(font, s, std::max(1, int(std::round(height * scale))));
    text.setScale({1 / scale, 1 / scale});
    text.setLetterSpacing(1.08f);
    text.setFillColor(color);
    const auto b = text.getLocalBounds();
    text.setOrigin({b.position.x + (centered ? b.size.x / 2 : 0), b.position.y + b.size.y / 2});
    text.setPosition({std::round(x * scale) / scale, std::round(y * scale) / scale});
    t.draw(text);
}

void button(const sf::Font& font, sf::RenderTarget& t, const MenuLayout& l, Action id, sf::FloatRect r,
            float focus, bool pressed, size_t unlocked) {
    static constexpr const char* titles[] = {"PLAY CAMPAIGN", "CONTINUE", "LEVEL SELECT", "HIGH SCORE",
                                             "INSTRUCTIONS",  "EXIT",     "BACK"};
    r.position.y += pressed ? 4.f : 0.f;
    float cy = r.position.y + r.size.y / 2;
    auto fg = blend(white, ink, focus);
    panel(t, {{r.position.x, r.position.y + 5}, {r.size.x, r.size.y}}, 15, ink,
          blend(C(6, 10, 22), C(193, 77, 12), focus));
    panel(t, r, 15, blend(C(78, 101, 148), C(255, 250, 170), focus),
          blend(C(41, 58, 96), C(255, 158, 26), focus));
    panel(t, {{r.position.x + 2, r.position.y + 2}, {r.size.x - 4, r.size.y - 4}}, 14,
          blend(C(28, 43, 76), C(255, 228, 100), focus), blend(C(15, 25, 51), C(255, 169, 29), focus));
    icon(t, id, {r.position.x + 47, cy}, blend(sky, ink, focus));
    shade(t, {{r.position.x + 83, cy - 15}, {2, 30}}, C(25, 37, 69, 70), C(143, 161, 190, 120));
    const std::string title = id == Continue ? std::format("CONTINUE  {:02}", unlocked) : titles[id];
    label(font, t, l, title, r.position.x + 108, cy, id == Back ? 29 : 25, fg);
    if (focus > 0 && id != Back) {
        float x = r.position.x + r.size.x - 48 + focus * 9;
        sf::Vertex arrow[] = {{{x - 7, cy - 11}, fg}, {{x, cy - 11}, fg},     {{x + 3, cy}, fg},
                              {{x + 10, cy}, fg},     {{x - 7, cy + 11}, fg}, {{x, cy + 11}, fg}};
        t.draw(arrow, 6, sf::PrimitiveType::TriangleStrip);
    }
}

void legend(const sf::Font& font, sf::RenderTarget& t, const MenuLayout& l) {
    float x = l.column - 195;
    auto key = [&](float offset, float w, auto s) {
        panel(t, {{x + offset, 829}, {w, 32}}, 5, C(85, 105, 139), C(62, 79, 109));
        panel(t, {{x + offset + 1, 830}, {w - 2, 30}}, 4, C(18, 31, 54), C(18, 31, 54));
        label(font, t, l, s, x + offset + w / 2, 845, 16, white, true);
    };
    key(0, 34, "W");
    key(40, 34, "S");
    label(font, t, l, "Navigate", x + 86, 845, 18, sky);
    key(212, 79, "ENTER");
    label(font, t, l, "Select", x + 305, 845, 18, sky);
}
} // namespace arcade
