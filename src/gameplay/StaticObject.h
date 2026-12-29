#pragma once
#include "core/GameObject.h"
class StaticObject : public GameObject {
  public:
    StaticObject(const sf::IntRect& rectangle, const sf::Vector2f& position);
    virtual ~StaticObject() = default;
    virtual bool isExpired() const = 0;
};
