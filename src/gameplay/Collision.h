#pragma once
#include "core/Grid.h"
#include "gameplay/Enemies.h"
#include "gameplay/Explosion.h"
#include "gameplay/Brick.h"
#include "gameplay/Door.h"
#include "gameplay/Bomb.h"

inline void collect(Robot& player, PowerUps& power) {
    if (auto p = dynamic_cast<BombPower*>(&power))
        player.collideWithBombPower(*p);
    else if (auto p = dynamic_cast<BombIncrease*>(&power))
        player.collideWithBombIncrease(*p);
    else if (auto p = dynamic_cast<Skate*>(&power))
        player.collideWithSkate(*p);
    else if (auto p = dynamic_cast<Heart*>(&power))
        player.collideWithHeart(*p);
    else if (auto p = dynamic_cast<Clock*>(&power))
        player.collideWithClock(*p);
    else if (auto p = dynamic_cast<Potion*>(&power))
        player.collideWithPotion(*p);
}

inline void resolveContacts(Grid& grid, DynamicObject& actor) {
    if (actor.dying())
        return;
    const auto r = actor.getGlobalBounds();
    auto player = dynamic_cast<Robot*>(&actor);
    auto enemy = dynamic_cast<Enemies*>(&actor);
    const int bottom = std::min(grid.height() - 1, int((r.top + r.height) / Grid::side));
    const int right = std::min(grid.width() - 1, int((r.left + r.width) / Grid::side));
    for (int y = std::max(0, int(r.top / Grid::side)); y <= bottom; ++y) {
        for (int x = std::max(0, int(r.left / Grid::side)); x <= right; ++x) {
            auto obj = grid.at(y * grid.width() + x).getObject();
            if (actor.dying())
                return;
            if (!obj || !actor.collide(*obj))
                continue;
            if (dynamic_cast<Explosion*>(obj))
                actor.explode();
            else if (dynamic_cast<Door*>(obj))
                actor.collideWithDoor();
            else if (auto bomb = dynamic_cast<Bomb*>(obj))
                actor.collideWithBomb(*bomb);
            else if (auto power = dynamic_cast<PowerUps*>(obj)) {
                if (player)
                    collect(*player, *power);
            } else if (dynamic_cast<SoftBrick*>(obj)) {
                if (player)
                    player->collideWithSoftBrick();
                else if (enemy && enemy->navigation.behavior != Behavior::Ghost)
                    actor.collideWithBrick();
            } else if (dynamic_cast<HardBrick*>(obj))
                actor.collideWithBrick();
        }
    }
}
