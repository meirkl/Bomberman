#pragma once
#include "gameplay/StaticObject.h"
#include "core/Utilities.h"

class Explosion final : public StaticObject {
    int m_ticks = 24;

  public:
    const ExplosionID shape;
    Explosion(ExplosionID shape, sf::Vector2f position);
    bool isExpired() const override { return m_ticks <= 0; }
    void tick() { --m_ticks; }
    int remaining() const { return m_ticks; }
};
