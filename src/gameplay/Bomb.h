#pragma once
#include "gameplay/StaticObject.h"
#include "gameplay/DynamicObject.h"
class Bomb : public StaticObject {
  public:
    TileKind kind() const final { return TileKind::Bomb; }
    explicit Bomb(const sf::Vector2f& position);
    bool isExpired() const override;
    int tick() { return --m_ticks; }
    int remaining() const { return m_ticks; }

  private:
    int m_ticks = 90;
};
