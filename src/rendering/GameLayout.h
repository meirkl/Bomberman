#pragma once
#include <SFML/Graphics/Rect.hpp>
#include <algorithm>
#include <cmath>

// UI coordinates are in a 1000-unit high canvas. The game viewport is in pixels
// and the camera rectangle is in simulation coordinates.
struct GameLayout {
    float scale, width, left, sidebar;
    sf::FloatRect viewport, camera;
    sf::Vector2f world;
    float zoom;

    GameLayout(sf::Vector2u screen, sf::Vector2f bounds, float tile) : world(bounds) {
        scale = std::min(screen.y / 1000.f, screen.x / 1280.f);
        width = screen.x / scale;
        const float height = std::round(848 * scale);
        const float available = std::round((width - 400) * scale);
        // Show about fourteen rows. Zoom in if the entire map would be narrower
        // than the screen, but limit magnification on super-ultrawide displays.
        zoom = std::max(height / (14 * tile), std::min(available / bounds.x, height / (12 * tile)));
        const float w = std::min(available, std::floor(bounds.x * zoom));
        const float h = std::min(height, std::floor(bounds.y * zoom));
        const float x = std::round((screen.x - w - 352 * scale) / 2);
        viewport = {{x, std::round((screen.y - h + 104 * scale) / 2)}, {w, h}};
        left = x / scale;
        sidebar = left + w / scale + 24;
        camera = {{0, 0}, {w / zoom, h / zoom}};
    }

    void follow(sf::Vector2f player, bool snap = false) {
        auto track = [&](float pos, float target, float size, float limit) {
            auto bounded = [=](float value) {
                return std::clamp(value, 0.f, std::max(0.f, limit - size));
            };
            float goal = bounded(target - size / 2);
            // Ease at the fixed simulation rate. Snap on spawn and settle at edges.
            float next = snap || std::abs(goal - pos) * zoom < .5f ? goal : std::lerp(pos, goal, .24f);
            // Keep the player visible even when repositioned between ticks.
            return std::clamp(next, bounded(target - .75f * size), bounded(target - .25f * size));
        };
        camera.position.x = track(camera.position.x, player.x, camera.size.x, world.x);
        camera.position.y = track(camera.position.y, player.y, camera.size.y, world.y);
    }

    sf::FloatRect map() const {
        float s = std::min(288 / world.x, 176 / world.y);
        return {{sidebar + 164 - world.x * s / 2, 180 - world.y * s / 2}, {world.x * s, world.y * s}};
    }
};
