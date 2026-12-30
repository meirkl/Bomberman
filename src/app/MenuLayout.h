#pragma once
#include <algorithm>
#include <array>
#include <SFML/Graphics/Rect.hpp>

// All controls use the same 1000-unit canvas for drawing and hit testing.
struct MenuLayout {
    static constexpr int rows = 6;
    float width;
    float column;
    float scale;

    MenuLayout(unsigned w, unsigned h)
        : width(std::max(1600.f, 1000.f * w / h)),
          column(width - std::clamp(330.f + (width - 1600.f) * .5f, 330.f, 515.f)), scale(w / width) {}

    sf::FloatRect row(int i) const { return {{column - 213, 329.f + i * 82.f}, {426, 68}}; }
    int hit(sf::Vector2f p) const {
        for (int i = 0; i < rows; ++i)
            if (row(i).contains(p))
                return i;
        return -1;
    }
    // Keep the character (left) and the wordmark (right) at their original size.
    float streakEnd() const { return column - 240; }
};
