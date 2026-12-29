#include "core/Session.h"
#include <cassert>
int main() {
    Session first;
    first.stage = 3;
    first.lives = 1;
    first.score = 900;
    first.paused = true;
    for (int n = 0; n < 500; n++)
        assert(!first.advance());
    assert(first.remaining == Session::stageTicks);
    first.paused = false;
    for (int n = 0; n < Session::hz; n++)
        assert(first.advance());
    assert(first.secondsLeft() == 239);
    Session second;
    assert(second.stage == 1 && second.lives == 3 && second.score == 0);
    first.beginStage();
    assert(first.stage == 3 && first.score == 900 && first.secondsLeft() == 240);
}
