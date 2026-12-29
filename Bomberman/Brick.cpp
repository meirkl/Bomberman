////////////////////////////////////////////////////////////
// Headers
#include "Brick.h"
#include "Utilities.h"
Brick::Brick(const sf::IntRect& rectangle, const sf::Vector2f& position)
	: StaticObject(rectangle, position)
{
}
HardBrick::HardBrick(const sf::Vector2f& position)
	: Brick({ 24,378,24,24 }, position)
{
}
bool HardBrick::isExpired() const
{
	return false;
}
SoftBrick::SoftBrick(const sf::Vector2f& position)
	: Brick({ 24,354,24,24 }, position)
{
}
bool SoftBrick::isExpired() const
{
	return false;
}
