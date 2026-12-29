#include "gameplay/Enemies.h"
Enemies::Enemies(const EnemyDefinition& def, sf::Vector2f position, size_t stage, int ordinal)
    : DynamicObject(def.animation == AnimationSet::Boss ? sf::IntRect{0, 0, 50, 50}
                                                        : sf::IntRect{0, def.row, 20, 30},
                    {position.x, position.y - 10}),
      m_animation(def.animation), m_health(def.health), m_direction(UP), m_score(def.points) {
    navigation.behavior = def.alternate && ordinal % 2 ? Behavior::Flank : def.behavior;
    setSpeed(def.speed + def.perStage * (stage - 1));
}

void Enemies::tryToMove(const sf::Vector2f& offset) {
    if (!m_explode) {
        m_previousPosition = getPosition();
        if (--m_directionTicks <= 0) {
            m_direction = static_cast<Direction>(randomInt(1, 4));
            m_directionTicks = 120;
        }

        switch (m_direction) {
        case UP:
            move({0.f, -offset.y * m_speed});
            break;
        case DOWN:
            move({0.f, offset.y * m_speed});
            break;
        case RIGHT:
            move({offset.x * m_speed, 0.f});
            break;
        case LEFT:
            move({-offset.x * m_speed, 0.f});
            break;
        default:;
        }
    }
}
void Enemies::collideWithBrick() {
    navigation.destination = -1;
    setPosition(m_previousPosition);
    m_direction = static_cast<Direction>(randomInt(1, 4, {m_direction}));
}
void Enemies::collideWithDoor() {
    collideWithBrick();
}
void Enemies::collideWithBomb(const Bomb& bomb) {
    collideWithBrick();
}
bool Enemies::isDead() {
    return m_explode && --m_deathTicks <= 0;
}
size_t Enemies::getScore() const {
    return m_score;
}
void Enemies::explode() {
    if (m_explode || m_immunity)
        return;
    if (--m_health > 0) {
        m_immunity = 90;
        return;
    }
    m_deathTicks = 60;
    m_explode = true;
}

void Enemies::steer(const sf::Vector2f& delta) {
    if (m_explode)
        return;
    m_previousPosition = getPosition();
    if (delta.x > 0)
        m_direction = RIGHT;
    else if (delta.x < 0)
        m_direction = LEFT;
    else if (delta.y > 0)
        m_direction = DOWN;
    else if (delta.y < 0)
        m_direction = UP;
    move(delta);
}
