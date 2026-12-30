#include "gameplay/PowerUps.h"
#include "core/Utilities.h"
PowerUps::PowerUps(SpriteId id, const sf::Vector2f& position)
    : StaticObject(id, position), m_power(true) {}
void PowerUps::givePower() {
    m_power = false;
}
bool PowerUps::isExpired() const {
    return !m_power;
}
BombPower::BombPower(const sf::Vector2f& position) : PowerUps(SpriteId::Range, position) {}
BombIncrease::BombIncrease(const sf::Vector2f& position) : PowerUps(SpriteId::Capacity, position) {}
Skate::Skate(const sf::Vector2f& position) : PowerUps(SpriteId::Speed, position) {}
Heart::Heart(const sf::Vector2f& position) : PowerUps(SpriteId::Heart, position) {}
Clock::Clock(const sf::Vector2f& position) // ice cream
    : PowerUps(SpriteId::Clock, position) {}
Potion::Potion(const sf::Vector2f& position) : PowerUps(SpriteId::PassBoxes, position) {}
