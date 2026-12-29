#include "Explosion.h"
#include "ResourceManager.h"

static sf::IntRect frame(ExplosionID shape)
{
    constexpr int offsets[][2] = {{0,270},{0,290},{0,310},{80,290},{80,270},{160,290},{160,270}};
    return {offsets[shape][0],offsets[shape][1],20,20};
}

Explosion::Explosion(ExplosionID id, sf::Vector2f p)
    : StaticObject(ResourceManager::getResource().getTexture(SPRITE_SHEET), frame(id), p), shape(id)
{
    setScale(3.f,3.f);
    thor::FrameAnimation animation;
    addAnimationFrame(animation, frame(id), 4);
    m_animator.addAnimation("explode", animation, sf::seconds(.8f));
    if (id == CENTER_EXPLOSION) ResourceManager::getResource().playSound("explosion");
}

void Explosion::playAnimation(int) { m_animator.playAnimation("explode", true); }
