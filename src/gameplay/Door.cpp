#include "gameplay/Door.h"
#include "core/Utilities.h"
Door::Door(const sf::Vector2f& position) : StaticObject(SpriteId::Door, position) {}
bool Door::isExpired() const {
    return false;
}
