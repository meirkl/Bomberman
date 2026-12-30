#include "core/Simulation.h"
#include <cassert>

static Outcome runUntilTransition(Simulation& game, Input input) {
    for (int tick = 0; tick < 210; ++tick) {
        auto result = game.step(input);
        input.bomb = false;
        if (result != Outcome::Playing)
            return result;
    }
    assert(false && "Expected a campaign transition");
    return Outcome::Playing;
}

int main() {
    Simulation practice(1, 2015, RunMode::Practice);
    assert(runUntilTransition(practice, {RIGHT}) == Outcome::Won);
    assert(practice.state().stage == 1 && practice.step() == Outcome::Won);
    Simulation resumed(2, 2015);
    assert(resumed.state().score == 0 && resumed.state().lives == 3);
    assert(runUntilTransition(resumed, {RIGHT}) == Outcome::Won);
    Simulation campaign;
    assert(campaign.state().secondsLeft() == 360);
    assert(runUntilTransition(campaign, {RIGHT}) == Outcome::Advanced);
    assert(campaign.state().stage == 2 && campaign.state().secondsLeft() == 240);
    assert(runUntilTransition(campaign, {RIGHT}) == Outcome::Won);
    assert(campaign.step() == Outcome::Won);

    Simulation replay;
    assert(replay.state().stage == 1);
    for (int lives : {2, 1, 0}) {
        auto result = runUntilTransition(replay, {STAND, true});
        assert(replay.state().lives == lives);
        assert(result == (lives ? Outcome::Restarted : Outcome::Lost));
    }
    assert(replay.step() == Outcome::Lost);
    assert(replay.state().lives == 0);

    Simulation fresh;
    assert(fresh.state().lives == 3 && fresh.state().stage == 1);
    assert(fresh.state().score == 0 && !fresh.state().paused);
}
