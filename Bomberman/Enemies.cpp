////////////////////////////////////////////////////////////
// Headers
#include "Enemies.h"
Enemies::Enemies(const sf::IntRect& rectangle, const sf::Vector2f& position)
	: DynamicObject(rectangle, position)
	, m_direction{ UP }
	, m_score(0)
{
}
void Enemies::tryToMove(const sf::Vector2f& offset)
{
	if (!m_explode) {
		m_previousPosition = getPosition();
		if (--m_directionTicks <= 0) {
			m_direction = static_cast<Direction>(random(1, 4));
			m_directionTicks = 120;
		}

		switch (m_direction) {
			case UP:
				move({ 0.f,-offset.y * m_speed });
				break;
			case DOWN:
				move({ 0.f,offset.y * m_speed });
				break;
			case RIGHT:
				move({ offset.x * m_speed ,0.f });
				break;
			case LEFT:
				move({ -offset.x * m_speed,0.f });
				break;
			default:;
		}
	}
}
void Enemies::collideWithBrick()
{
	navigation.destination = -1;
	setPosition(m_previousPosition);
	m_direction = static_cast<Direction>(random(1, 4, { m_direction }));
}
void Enemies::collideWithDoor()
{
	collideWithBrick();
}
void Enemies::cillideWithBomb(const Bomb& bomb)
{
	collideWithBrick();
}
bool Enemies::isDead()
{
	return m_explode && --m_deathTicks <= 0;
}
size_t Enemies::getScore() const
{
	return m_score;
}
void Enemies::explode()
{
	if (m_explode) return;
	m_deathTicks = 60;
	m_explode = true;
}
Barom::Barom(const sf::Vector2f& position)
	: Enemies({ 0,90,20,30 }, { position.x, position.y - 10 })
{
	m_score = 100;

}
Onil::Onil(const sf::Vector2f& position)
	: Enemies({ 0,120,20,30 }, { position.x, position.y - 10 })
{
	navigation.behavior = Behavior::Hunt;
	m_score = 200;

}
Minvo::Minvo(const sf::Vector2f& position)
	: Enemies({ 0,150,20,30 }, { position.x, position.y - 10 })
{
	navigation.behavior = Behavior::Ambush;
	m_score = 800;

}
Pass::Pass(const sf::Vector2f& position)
	: Enemies({ 0,180,20,30 }, { position.x, position.y - 10 })
{
	navigation.behavior = Behavior::Evade;
	m_score = 4000;

}
Pontan::Pontan(const sf::Vector2f& position)
	: Enemies({ 0,210,20,30 }, { position.x, position.y - 10 })
{
	navigation.behavior = Behavior::Ghost;
	m_score = 8000;

}
Master::Master(const sf::Vector2f& position)
	: Enemies({ 0,0,50,50 }, { position.x, position.y - 10 })
	, m_lives(3)
{
	m_score = 12000;

}
void Master::explode()
{
	if (!m_explode && !m_immunity) {
		m_immunity = 90;
		--m_lives;
		if (!m_lives) {
			Enemies::explode();
		}
	}
}
Altair::Altair(const sf::Vector2f& position)
	: Enemies({ 0,240,20,30 }, { position.x, position.y - 10 })
{
	navigation.behavior = Behavior::Hunt;
	m_score = 10000;

}
void Enemies::steer(const sf::Vector2f& delta)
{
	if (m_explode) return;
	m_previousPosition = getPosition();
	if (delta.x > 0) m_direction = RIGHT;
	else if (delta.x < 0) m_direction = LEFT;
	else if (delta.y > 0) m_direction = DOWN;
	else if (delta.y < 0) m_direction = UP;
	move(delta);
}
