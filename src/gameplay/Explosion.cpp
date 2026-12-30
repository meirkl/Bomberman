#include "gameplay/Explosion.h"

static SpriteId flameSprite(ExplosionID shape) {
    constexpr SpriteId flames[] = {
        SpriteId::FlameCenter, SpriteId::FlameUp,       SpriteId::FlameDown,      SpriteId::FlameRight,
        SpriteId::FlameLeft,   SpriteId::FlameVertical, SpriteId::FlameHorizontal};
    return flames[shape];
}

Explosion::Explosion(ExplosionID id, sf::Vector2f p, bool origin) : StaticObject(flameSprite(id), p) {
    add(id, origin);
}

void Explosion::add(ExplosionID shape, bool origin) {
    m_origin = origin;
    lifetimes[shape] = m_ticks = duration;
}

void Explosion::tick() {
    --m_ticks;
    for (auto& ticks : lifetimes)
        if (ticks > 0)
            --ticks;
}

SpriteId Explosion::activeSprite() const {
    auto shape = CENTER_EXPLOSION;
    bool first = true;
    for (size_t i = 0; i < lifetimes.size(); ++i) {
        if (!lifetimes[i])
            continue;
        const auto segment = static_cast<ExplosionID>(i);
        shape = first ? segment : joinFlames(shape, segment);
        first = false;
    }
    return flameSprite(shape);
}
