#include "gameplay/Explosion.h"

static sf::IntRect frame(ExplosionID shape) {
    constexpr int offsets[][2] = {{0, 270},  {0, 290},   {0, 310},  {80, 290},
                                  {80, 270}, {160, 290}, {160, 270}};
    return {offsets[shape][0], offsets[shape][1], 20, 20};
}

Explosion::Explosion(ExplosionID id, sf::Vector2f p) : StaticObject(frame(id), p), shape(id) {
    setScale(3.f);
}
