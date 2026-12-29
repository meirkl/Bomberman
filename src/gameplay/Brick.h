#pragma once
#include "core/GameObject.h"
#include "gameplay/StaticObject.h"
class Brick : public StaticObject {
  public:
    explicit Brick(const sf::IntRect& rectangle, const sf::Vector2f& position);
    virtual ~Brick() = default;
};
class HardBrick : public Brick {
  public:
    explicit HardBrick(const sf::Vector2f& position);
    bool isExpired() const override;
};
class SoftBrick : public Brick {
  public:
    explicit SoftBrick(const sf::Vector2f& position);
    bool isExpired() const override;
};
