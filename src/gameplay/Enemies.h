#pragma once
#include "gameplay/DynamicObject.h"
#include "core/Utilities.h"
#include "ai/SmartMove.h"
#include "gameplay/Robot.h"
#include "infrastructure/EnemyCatalog.h"
class Enemies final : public DynamicObject {
  public:
    Enemies(const EnemyDefinition& def, sf::Vector2f position, size_t stage, int ordinal = 0);
    AnimationSet animation() const { return m_animation; }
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
    AnimationSet m_animation;
    int m_health;
    // Member data
    Direction m_direction;
    int m_directionTicks = 120;
    int m_immunity = 0;
    size_t m_score;
};
