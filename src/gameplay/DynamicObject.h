#pragma once
#include "core/GameObject.h"
#include "core/Tile.h"
class Bomb;
class DynamicObject : public GameObject {
  public:
    DynamicObject(SpriteId id, const sf::Vector2f& position, sf::Vector2f size);
    virtual ~DynamicObject() = default;
    virtual float speed();
    virtual void setSpeed(float speed);
    virtual void tryToMove(const sf::Vector2f& offset) = 0;
    sf::Vector2f getPreviousPosition() const;
    sf::FloatRect getGlobalBounds() const override;
    sf::Vector2f collisionCenter() const;
    virtual void collideWithBrick() = 0;
    virtual void collideWithDoor() = 0;
    virtual void collideWithBomb(const Bomb& bomb) = 0;
    virtual void explode() = 0;
    int dying() const { return m_deathTicks; }
    virtual bool isDead() = 0;

  protected:
    // Member data
    float m_speed;
    sf::Vector2f m_previousPosition;
    int m_deathTicks = 0;
    bool m_explode;
};
