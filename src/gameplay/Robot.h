#pragma once
#include "gameplay/DynamicObject.h"
#include "gameplay/PowerUps.h"
#include "core/Session.h"

#include <SFML/System/Vector2.hpp>
class Grid;
class Robot : public DynamicObject {
  public:
    static constexpr int deathTicks = 60;
    Robot(const sf::Vector2f& position, Session& session);

    void tryToMove(const sf::Vector2f& offset) override;
    void collideWithBrick() override;
    void collideWithSoftBrick();
    void collideWithHardBrick();
    void collideWithDoor() override;
    void collideWithBomb(const Bomb& bomb) override;
    void collideWithEnemy();
    void collideWithBombPower(BombPower& power);
    void collideWithSkate(Skate& power);
    void collideWithBombIncrease(BombIncrease& power);
    void collideWithHeart(Heart& power) const;
    void collideWithClock(Clock& power) const;
    void collideWithPotion(Potion& power);
    void dropBomb(Grid& grid);
    void returnBomb();
    void protect() { m_shieldTicks = 60; }
    bool protectedNow() const { return m_shieldTicks > 0; }
    void explode() override;
    bool isDead() override;
    bool levelCompleted() const;
    size_t getBombRadius() const;

  private:
    Session& m_session;
    int m_shieldTicks = 0;
    bool m_canMove;
    Direction m_direction;
    bool m_hit;
    size_t m_numOfBombs;
    size_t m_bombStack;
    size_t m_bombRadius;
    bool m_levelCompleted;
    bool m_potion;
};
