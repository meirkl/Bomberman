#include "core/Simulation.h"
#include <chrono>
#include <iostream>

using BenchClock = std::chrono::steady_clock;

int main() {
    // Exclude file loading and rendering. Repeat the same opening on each stage.
    const LevelLoader campaign;
    for (size_t stage = 1; stage <= campaign.count(); ++stage) {
        BenchClock::duration elapsed{};
        int ticks = 0;
        for (int run = 0; run < 80; ++run) {
            Simulation game(stage, 2015 + run);
            auto start = BenchClock::now();
            for (int t = 0; t < 120; ++t) {
                game.step({t < 25 ? LEFT : STAND, t == 0});
                ++ticks;
            }
            elapsed += BenchClock::now() - start;
        }
        std::cout << "stage " << stage << " us/tick "
                  << std::chrono::duration<double, std::micro>(elapsed).count() / ticks << '\n';
    }
    for (int count : {5, 100, 500}) {
        BlastMap map;
        map.width = 64;
        map.cells.resize(4096);
        for (int i = 0; i < count; ++i)
            map.cells[(i * 137) % 4096] = {BlastMap::Kind::Bomb, i * 17 % 90};
        auto start = BenchClock::now();
        int total = 0;
        for (int i = 0; i < 500; ++i) {
            auto sample = map;
            sample.forecast(4);
            total += sample.cells[i].ticks;
        }
        std::cout << count << " bombs us/forecast "
                  << std::chrono::duration<double, std::micro>(BenchClock::now() - start).count() / 500
                  << " checksum " << total << '\n';
    }
}
