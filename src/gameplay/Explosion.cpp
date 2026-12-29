#include "gameplay/Explosion.h"

static sf::IntRect frame(ExplosionID shape) {
    constexpr int offsets[][2] = {{0, 270},  {0, 290},   {0, 310},  {80, 290},
                                  {80, 270}, {160, 290}, {160, 270}};
    return {offsets[shape][0], offsets[shape][1], 20, 20};
}

Explosion::Explosion(ExplosionID id, sf::Vector2f p, bool origin) : StaticObject(frame(id), p) {
    setScale(3.f);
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

sf::IntRect Explosion::animationFrame() const {
    auto shape = CENTER_EXPLOSION;
    bool first = true;
    for (size_t i = 0; i < lifetimes.size(); ++i) {
        if (!lifetimes[i])
            continue;
        const auto segment = static_cast<ExplosionID>(i);
        shape = first ? segment : joinFlames(shape, segment);
        first = false;
    }
    auto rect = frame(shape);
    rect.left += rect.width * ((duration - m_ticks) / (duration / 4));
    return rect;
}
