#pragma once
#include "gameplay/StaticObject.h"
class Door : public StaticObject {
  public:
    TileKind kind() const final { return TileKind::Door; }
    explicit Door(const sf::Vector2f& position);

    bool isExpired() const override;
};
