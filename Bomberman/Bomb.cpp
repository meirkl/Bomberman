////////////////////////////////////////////////////////////
// Headers
#include "Bomb.h"
#include "Utilities.h"
Bomb::Bomb(const sf::Vector2f& position)
	: StaticObject({ 0,64,20,20 }, position)
{
}
bool Bomb::isExpired() const
{
	return false;
}
