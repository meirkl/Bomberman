#include "gameplay/Bomb.h"
#include "core/Utilities.h"
Bomb::Bomb(const sf::Vector2f& position) : StaticObject(SpriteId::Bomb, position, {50, 50}) {}
bool Bomb::isExpired() const {
    return false;
}
