#pragma once
#include "gameplay/DynamicObject.h"
#include "core/Utilities.h"
#include "ai/SmartMove.h"
#include "gameplay/Robot.h"
#include "infrastructure/EnemyCatalog.h"
class Enemies final : public DynamicObject {
  public:
    Enemies(const EnemyDefinition& def, sf::Vector2f position, size_t stage, int ordinal = 0);
    SpriteId activeSprite() const {
        if (dying() || injured())
            return m_art.hit;
        return m_direction == LEFT || m_direction == DOWN ? m_art.left : m_art.right;
    }
    int health() const { return m_health; }
    virtual ~Enemies() = default;

    SmartMove navigation;
    Direction facing() const { return m_direction; }
    bool injured() const { return m_immunity > 66; }
    void steer(const sf::Vector2f& delta);
    void tryToMove(const sf::Vector2f& offset) override;
    void collideWithBrick() override;
    void collideWithDoor() override;
    void collideWithBomb(const Bomb& bomb) override;
    bool isDead() override;
    void tick() {
        if (m_immunity)
            --m_immunity;
    }
    size_t getScore() const;
    void explode() override;

  private:
    EnemyArt m_art;
    int m_health;
    // Member data
    Direction m_direction;
    int m_directionTicks = 120;
    int m_immunity = 0;
    size_t m_score;
};
