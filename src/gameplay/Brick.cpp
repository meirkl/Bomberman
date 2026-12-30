#include "gameplay/Brick.h"
#include "core/Utilities.h"
Brick::Brick(SpriteId id, const sf::Vector2f& position) : StaticObject(id, position) {}
HardBrick::HardBrick(const sf::Vector2f& position) : Brick(SpriteId::Wall, position) {}
bool HardBrick::isExpired() const {
    return false;
}
SoftBrick::SoftBrick(const sf::Vector2f& position) : Brick(SpriteId::Box, position) {}
bool SoftBrick::isExpired() const {
    return false;
}
