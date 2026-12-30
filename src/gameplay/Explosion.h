#pragma once
#include "gameplay/StaticObject.h"
#include "core/Utilities.h"

class Explosion final : public StaticObject {
    // A newer blast can cross an older one before the first animation ends.
    std::array<int, HORIZONTAL_EXPLOSION + 1> lifetimes{};
    static constexpr int duration = flameDuration;
    int m_ticks = duration;
    bool m_origin;

  public:
    TileKind kind() const final { return TileKind::Flame; }
    bool bombOrigin() const { return m_origin; }
    Explosion(ExplosionID shape, sf::Vector2f position, bool origin = false);
    void add(ExplosionID shape, bool origin = false);
    SpriteId activeSprite() const;
    unsigned age() const { return duration - m_ticks; }
    bool isExpired() const override { return m_ticks <= 0; }
    void tick();
    int remaining() const { return m_ticks; }
};
