////////////////////////////////////////////////////////////
// Headers
#include "DynamicObject.h"
DynamicObject::DynamicObject(const sf::IntRect& rectangle, const sf::Vector2f& position)
	: GameObject(rectangle, position)
	, m_speed{ 120.f }
	, m_previousPosition{ position }
	, m_explode(false)
{
}
float DynamicObject::getSpped()
{
	return m_speed;
}
void DynamicObject::setSpeed(float speed)
{
	m_speed = speed;
}
sf::Vector2f DynamicObject::getPreviousPosition() const
{
	return m_previousPosition;
}
sf::FloatRect DynamicObject::getGlobalBounds() const
{
	const auto p = getPosition();
	const auto r = getTextureRect();
	return { p.x + 3*SCALE, p.y + 10*SCALE, (r.width-5)*SCALE, (r.height-15)*SCALE };
}
sf::Vector2f DynamicObject::collisionCenter() const
{
	const auto bounds = getGlobalBounds();
	return { bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f };
}
