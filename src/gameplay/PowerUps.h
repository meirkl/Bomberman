#pragma once
#include "gameplay/StaticObject.h"
class PowerUps : public StaticObject {

  public:
    PowerUps(const sf::IntRect& rectangle, const sf::Vector2f& position);
    virtual ~PowerUps() = default;

    virtual void givePower();
    bool isExpired() const override;

  protected:
    bool m_power;
};

class BombPower : public PowerUps {
  public:
    explicit BombPower(const sf::Vector2f& position);
};

class BombIncrease : public PowerUps {
  public:
    explicit BombIncrease(const sf::Vector2f& position);
};

class Skate : public PowerUps {
  public:
    explicit Skate(const sf::Vector2f& position);
};

class Heart : public PowerUps {
  public:
    explicit Heart(const sf::Vector2f& position);
};

class Clock : public PowerUps {
  public:
    explicit Clock(const sf::Vector2f& position);
};

class Potion : public PowerUps {
  public:
    explicit Potion(const sf::Vector2f& position);
};
