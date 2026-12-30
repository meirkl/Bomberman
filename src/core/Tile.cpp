#include "core/Tile.h"
#include "gameplay/Brick.h"
#include "gameplay/Bomb.h"
#include "gameplay/Explosion.h"
#include "gameplay/PowerUps.h"
Tile::Tile(const sf::FloatRect& rect, std::unique_ptr<StaticObject>&& object)
    : m_rect{rect}, m_staticObject(std::move(object)) {}
sf::Vector2f Tile::getPosition() const {
    return {m_rect.left, m_rect.top};
}
bool Tile::isEmpty() const {
    return !m_staticObject;
}
void Tile::setObject(std::unique_ptr<StaticObject>&& object) {
    if (!dynamic_cast<HardBrick*>(m_staticObject.get()))
        m_staticObject = std::move(object);
}
StaticObject* Tile::getObject() const {
    return m_staticObject.get();
}
sf::FloatRect Tile::getRect() const {
    return m_rect;
}
void Tile::update(std::mt19937& random) {
    if (m_staticObject) {
        if (auto flame = dynamic_cast<Explosion*>(m_staticObject.get()))
            flame->tick();
        if (m_staticObject->isExpired()) {
            auto explosion = dynamic_cast<Explosion*>(m_staticObject.get());
            if (explosion && explosion->bombOrigin() && isPrime(randomInt(random, 1, 100))) {
                const auto p = explosion->getPosition();
                switch (randomInt(random, 0, 5)) {
                case 0:
                    m_staticObject = std::make_unique<Skate>(p);
                    break;
                case 1:
                    m_staticObject = std::make_unique<Heart>(p);
                    break;
                case 2:
                    m_staticObject = std::make_unique<BombPower>(p);
                    break;
                case 3:
                    m_staticObject = std::make_unique<Clock>(p);
                    break;
                case 4:
                    m_staticObject = std::make_unique<BombIncrease>(p);
                    break;
                case 5:
                    m_staticObject = std::make_unique<Potion>(p);
                    break;
                }
            } else
                m_staticObject = nullptr;
        }
    }
}
bool Tile::isPrime(unsigned val) {
    if (val < 2)
        return false;
    if (val == 2)
        return true;
    if (val % 2 == 0)
        return false;

    for (auto i = 3u; i <= val / 2; i += 2)
        if (val % i == 0)
            return false;

    return true;
}
