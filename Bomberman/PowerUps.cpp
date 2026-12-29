////////////////////////////////////////////////////////////
// Headers
#include "PowerUps.h"
#include "Utilities.h"
PowerUps::PowerUps(const sf::IntRect& rectangle, const sf::Vector2f& position)
	: StaticObject(rectangle, position)
	, m_power(true)
{
}
void PowerUps::givePower()
{
	m_power = false;
}
bool PowerUps::isExpired() const
{
	return !m_power;

}
BombPower::BombPower(const sf::Vector2f& position)
	: PowerUps({ 0,330,24,24 }, position)
{
}
BombIncrease::BombIncrease(const sf::Vector2f& position)
	: PowerUps({ 48,330,24,24 }, position)
{
}
Skate::Skate(const sf::Vector2f& position)
	: PowerUps({ 96,330,24,24 }, position)
{
}
Heart::Heart(const sf::Vector2f& position)
	: PowerUps({ 192,330,24,24 }, position)
{
}
Clock::Clock(const sf::Vector2f& position) // ice cream
	: PowerUps({ 168,354,24,24 }, position)
{
}
Potion::Potion(const sf::Vector2f& position)
	: PowerUps({ 144,330,24,24 }, position)
{
}
