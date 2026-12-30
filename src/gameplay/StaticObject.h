#pragma once
#include "core/GameObject.h"
class StaticObject : public GameObject {
  public:
    StaticObject(SpriteId id, const sf::Vector2f& position, sf::Vector2f size = {60, 60});
    virtual ~StaticObject() = default;
    virtual TileKind kind() const = 0;
    virtual bool isExpired() const = 0;
};
