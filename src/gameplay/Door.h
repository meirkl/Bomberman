#pragma once
#include "gameplay/StaticObject.h"
class Door : public StaticObject {
  public:
    explicit Door(const sf::Vector2f& position);

    bool isExpired() const override;
};
