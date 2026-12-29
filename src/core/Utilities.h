#pragma once

#include <array>
#include <algorithm>
#include <vector>
#include <cstdint>
#include <random>

enum ExplosionID {
    CENTER_EXPLOSION,
    UP_EXPLOSION,
    DOWN_EXPLOSION,
    RIGHT_EXPLOSION,
    LEFT_EXPLOSION,
    VERTICAL_EXPLOSION,
    HORIZONTAL_EXPLOSION
};

// Opposing tips join into a straight flame. A crossing uses the center sprite.
constexpr ExplosionID joinFlames(ExplosionID a, ExplosionID b) {
    if (a == b)
        return a;
    auto axis = [](ExplosionID shape) {
        switch (shape) {
        case UP_EXPLOSION:
        case DOWN_EXPLOSION:
            return VERTICAL_EXPLOSION;
        case LEFT_EXPLOSION:
        case RIGHT_EXPLOSION:
            return HORIZONTAL_EXPLOSION;
        default:
            return shape;
        }
    };
    return axis(a) == axis(b) ? axis(a) : CENTER_EXPLOSION;
}

enum Direction { INIT, UP, DOWN, RIGHT, LEFT, STAND };

constexpr const char* SPRITE_SHEET = "sprite_sheet";

/// \brief generates a random number in given range
/// \param min The smallest number
/// \param max The biggest number
/// \param exclusions The numbers that we don't want
/// \return a random number
/// \rd Will be used to obtain a seed for the random number engine
/// \gen Standard mersenne_twister_engine seeded with rd()
inline int randomInt(int min = INT32_MIN, int max = INT32_MAX,
                     const std::vector<int>&& exclusions = {}) {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dis(min, max);
    int val;
    do {
        val = dis(gen);
    } while (std::find(exclusions.cbegin(), exclusions.cend(), val) != exclusions.cend());

    return val;
}
