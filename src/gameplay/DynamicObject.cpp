#include "gameplay/DynamicObject.h"
DynamicObject::DynamicObject(SpriteId id, const sf::Vector2f& position, sf::Vector2f size)
    : GameObject(id, position, size), m_speed{120.f}, m_previousPosition{position}, m_explode(false) {}
float DynamicObject::speed() {
    return m_speed;
}
void DynamicObject::setSpeed(float speed) {
    m_speed = speed;
}
sf::Vector2f DynamicObject::getPreviousPosition() const {
    return m_previousPosition;
}
sf::FloatRect DynamicObject::getGlobalBounds() const {
    const auto p = getPosition();
    const auto r = size();
    return {p.x + 3 * SCALE, p.y + 10 * SCALE, r.x - 5 * SCALE, r.y - 15 * SCALE};
}
sf::Vector2f DynamicObject::collisionCenter() const {
    const auto bounds = getGlobalBounds();
    return {bounds.left + bounds.width / 2.f, bounds.top + bounds.height / 2.f};
}
