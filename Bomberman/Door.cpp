////////////////////////////////////////////////////////////
// Headers
#include "Door.h"
#include "Utilities.h"
Door::Door(const sf::Vector2f& position)
	: StaticObject({ 0,402,20,20 }, position)
{
	setScale(3.f);
}
bool Door::isExpired() const
{
	return false;
}
