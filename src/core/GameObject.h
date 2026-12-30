#pragma once
#include "core/Utilities.h"
#include "core/SpriteId.h"
#include <SFML/Graphics/Rect.hpp>

constexpr float SCALE = 2.5f;

// Geometry only. No window, textures or hardware-backed SFML objects.
class GameObject {
    sf::Vector2f position;
    SpriteId sprite;
    sf::Vector2f extent;

  public:
    GameObject(SpriteId id, sf::Vector2f p, sf::Vector2f size) : position(p), sprite(id), extent(size) {}
    virtual ~GameObject() = default;
    sf::Vector2f getPosition() const { return position; }
    void setPosition(sf::Vector2f p) { position = p; }
    void move(sf::Vector2f delta) { position += delta; }
    SpriteId spriteId() const { return sprite; }
    sf::Vector2f size() const { return extent; }
    virtual sf::FloatRect getGlobalBounds() const {
        return {position.x, position.y, extent.x, extent.y};
    }
    bool collide(const GameObject& other) const {
        return getGlobalBounds().intersects(other.getGlobalBounds());
    }
};
