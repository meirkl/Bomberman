#pragma once

#include <array>
#include <algorithm>
#include <vector>
#include <cstdint>
#include <random>

inline constexpr int flameDuration = 24;

enum class TileKind : uint8_t { Floor, Wall, Box, Bomb, Flame, Door, Pickup };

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

// Each simulation and its actors own their random streams.
inline int randomInt(auto& engine, int min, int max, int excluded = -1) {
    std::uniform_int_distribution<int> dis(min, max);
    int value;
    do {
        value = dis(engine);
    } while (value == excluded);
    return value;
}
