#pragma once
#include <array>
#include <cstddef>
#include <chrono>

struct Session {
    using Tick = std::chrono::duration<int, std::ratio<1, 30>>;
    static constexpr int hz = Tick::period::den;
    static constexpr int stageTicks = 240 * hz;
    std::size_t stage = 1, lives = 3, score = 0;
    std::array<bool, 4> upgrades{};
    bool paused = false;
    bool collected = false, detonated = false;
    unsigned ticks = 0;
    int remaining = stageTicks;

    void beginStage() {
        remaining = stageTicks;
        upgrades.fill(false);
    }
    bool advance() {
        if (paused)
            return false;
        ++ticks;
        collected = detonated = false;
        if (remaining > 0)
            --remaining;
        return true;
    }
    int secondsLeft() const { return (remaining + hz - 1) / hz; }
};
