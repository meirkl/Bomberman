#include "gameplay/Robot.h"
#include "core/Utilities.h"
#include "gameplay/Bomb.h"
#include "core/Grid.h"

Robot::Robot(const sf::Vector2f& position, Session& session)
    : DynamicObject(SpriteId::Idle, position, {50, 75}), m_session(session), m_canMove(true),
      m_direction(STAND), m_hit(false), m_numOfBombs{1}, m_bombStack{1}, m_bombRadius{1},
      m_levelCompleted(false), m_potion(false) {}
void Robot::tryToMove(const sf::Vector2f& offset) {
    if (protectedNow())
        --m_shieldTicks;
    if (m_canMove) {
        m_previousPosition = getPosition();
        move(offset);
    }
}
void Robot::collideWithBrick() {
    setPosition(m_previousPosition);
}
void Robot::collideWithSoftBrick() {
    if (!m_potion)
        setPosition(m_previousPosition);
}
void Robot::collideWithHardBrick() {
    setPosition(m_previousPosition);
}
void Robot::collideWithDoor() {
    m_levelCompleted = true;
}
void Robot::collideWithBomb(const Bomb&) {
    // The player can walk out of a bomb placed under their feet.
}
void Robot::collideWithEnemy() {
    explode();
}
void Robot::collideWithBombPower(BombPower& power) {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        ++m_bombRadius;
        m_session.upgrades[0] = true;
    }
}
void Robot::collideWithSkate(Skate& power) {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        m_speed += 10.f;
        m_session.upgrades[2] = true;
    }
}
void Robot::collideWithBombIncrease(BombIncrease& power) {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        ++m_numOfBombs;
        ++m_bombStack;
        m_session.upgrades[1] = true;
    }
}
void Robot::collideWithHeart(Heart& power) const {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        if (m_session.lives < 3)
            ++m_session.lives;
    }
}
void Robot::collideWithClock(Clock& power) const {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        m_session.remaining = Session::stageTicks;
    }
}

void Robot::collideWithPotion(Potion& power) {
    if (!power.isExpired()) {
        m_session.collected = true;
        power.givePower();
        m_potion = true;
        m_session.upgrades[3] = true;
    }
}
void Robot::dropBomb(Grid& grid) {
    auto tile = grid.find(collisionCenter());
    if (m_canMove && m_bombStack && tile && tile->isEmpty()) {
        grid.set(grid.index(collisionCenter()), std::make_unique<Bomb>(tile->getPosition()));
        m_bombStack -= 1;
    }
}
void Robot::returnBomb() {
    if (m_bombStack < m_numOfBombs)
        ++m_bombStack;
}
void Robot::explode() {
    if (!m_hit && !protectedNow()) {
        m_deathTicks = deathTicks;
        m_hit = true;
        m_canMove = false;
    }
}
bool Robot::isDead() {
    if (m_hit && --m_deathTicks <= 0) {
        m_hit = false;
        return true;
    }
    return false;
}
bool Robot::levelCompleted() const {
    return m_levelCompleted;
}
size_t Robot::getBombRadius() const {
    return m_bombRadius;
}
