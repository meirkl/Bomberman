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

template <class Actor> void resolveContacts(Grid& grid, Actor& actor) {
    if (actor.dying())
        return;
    const auto r = actor.getGlobalBounds();
    constexpr bool player = std::is_same_v<Actor, Robot>;
    const int bottom = std::min(grid.height() - 1, int((r.position.y + r.size.y) / Grid::side));
    const int right = std::min(grid.width() - 1, int((r.position.x + r.size.x) / Grid::side));
    for (int y = std::max(0, int(r.position.y / Grid::side)); y <= bottom; ++y) {
        for (int x = std::max(0, int(r.position.x / Grid::side)); x <= right; ++x) {
            auto& tile = grid.at(y * grid.width() + x);
            auto obj = tile.getObject();
            if (actor.dying())
                return;
            if (!obj || !actor.collide(*obj))
                continue;
            switch (tile.kind()) {
            case TileKind::Flame:
                actor.explode();
                break;
            case TileKind::Door:
                actor.collideWithDoor();
                break;
            case TileKind::Bomb:
                actor.collideWithBomb(static_cast<const Bomb&>(*obj));
                break;
            case TileKind::Pickup:
                if constexpr (player)
                    collect(actor, static_cast<PowerUps&>(*obj));
                break;
            case TileKind::Box:
                if constexpr (player)
                    actor.collideWithSoftBrick();
                else if (actor.navigation.behavior != Behavior::Ghost)
                    actor.collideWithBrick();
                break;
            case TileKind::Wall:
                actor.collideWithBrick();
                break;
            case TileKind::Floor:
                break;
            }
        }
    }
}
