#pragma once
#include "ai/Routes.h"

enum class Behavior { Wander, Hunt, Ambush, Evade, Flank, Ghost };

struct SmartEnemy {
    Behavior behavior = Behavior::Wander;
    int destination = -1;
    int previous = -1;

    const Routes& route(const Navigation& nav, const BlastMap& map, int i) const;
    int choose(const Navigation& nav, const BlastMap& map, int i) const;
    bool canEnter(const BlastMap::Cell& c) const;
};
