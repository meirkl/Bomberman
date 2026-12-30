#pragma once
#include "app/Executable.h"
#include "infrastructure/LevelLoader.h"
#include "infrastructure/ScoreRepository.h"

inline size_t continueStage(const LevelLoader& levels, const StageRecords& records) {
    size_t stage = 1;
    while (stage < levels.count()) {
        auto it = records.find(levels.stage(stage).path);
        if (it == records.end() || !it->second.campaignClear)
            break;
        ++stage;
    }
    return stage;
}

struct LevelGrid {
    static constexpr int columns = 5;
    static constexpr int capacity = columns * 2;
    static sf::FloatRect card(int i) {
        return {{49.f + (i % columns) * 304, 169.f + (i / columns) * 375}, {286, 356}};
    }
    static int hit(sf::Vector2f point, int count) {
        for (int i = 0; i < count; ++i)
            if (card(i).contains(point))
                return i;
        return -1;
    }
};

class LevelSelect : public Executable {
  public:
    using Executable::Executable;
    void run() override;
};
