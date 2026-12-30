#include "gameplay/StaticObject.h"
StaticObject::StaticObject(SpriteId id, const sf::Vector2f& position, sf::Vector2f size)
    : GameObject(id, position, size) {}
