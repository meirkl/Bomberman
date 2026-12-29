#pragma once
// Headers
#include "DynamicObject.h"
#include "Utilities.h"
#include "SmartMove.h"
#include "Robot.h"
#include "SmartEnemy.h"
class Enemies : public DynamicObject {
public:
	Enemies(const sf::IntRect& rectangle, const sf::Vector2f& position);
	virtual ~Enemies() = default;

	SmartMove navigation;
	Direction facing() const { return m_direction; }
	bool injured() const { return m_immunity > 66; }
	void steer(const sf::Vector2f& delta);
	void tryToMove(const sf::Vector2f& offset) override;
	void collideWithBrick() override;
	void collideWithDoor() override;
	void cillideWithBomb(const Bomb& bomb) override;
	bool isDead() override;
	void tick() { if (m_immunity) --m_immunity; }
	size_t getScore() const;
	void explode() override;
protected:
	// Member data
	Direction m_direction;
	int m_directionTicks = 120;
	int m_immunity = 0;
	size_t m_score;
};

class Barom : public Enemies {

public:
	explicit Barom(const sf::Vector2f& position);
};

class Onil : public Enemies {
public:
	explicit Onil(const sf::Vector2f& position);
};

class Minvo : public Enemies {
public:
	explicit Minvo(const sf::Vector2f& position);
};

class Pass : public Enemies {
public:
	explicit Pass(const sf::Vector2f& position);
};

class Pontan : public Enemies {
public:
	explicit Pontan(const sf::Vector2f& position);
};

class Master : public Enemies {
public:
	explicit Master(const sf::Vector2f& position);
	void explode() override;
private:
	// Member data

	size_t m_lives;
};

class Altair : public Enemies {
public:
	explicit Altair(const sf::Vector2f& position);
};
