#pragma once
#include "core/GameObject.h"
#include "gameplay/StaticObject.h"
class Brick : public StaticObject {
  public:
    explicit Brick(SpriteId id, const sf::Vector2f& position);
    virtual ~Brick() = default;
};
class HardBrick : public Brick {
  public:
    TileKind kind() const final { return TileKind::Wall; }
    explicit HardBrick(const sf::Vector2f& position);
    bool isExpired() const override;
};
class SoftBrick : public Brick {
  public:
    TileKind kind() const final { return TileKind::Box; }
    explicit SoftBrick(const sf::Vector2f& position);
    bool isExpired() const override;
};
