#pragma once
#include "core/Utilities.h"
#include <SFML/Graphics/Rect.hpp>

constexpr float SCALE = 2.5f;

// Geometry only. No window, textures or hardware-backed SFML objects.
class GameObject {
    sf::Vector2f position;
    sf::IntRect region;
    float scale = SCALE;

  public:
    GameObject(sf::IntRect frame, sf::Vector2f p) : position(p), region(frame) {}
    virtual ~GameObject() = default;
    sf::Vector2f getPosition() const { return position; }
    void setPosition(sf::Vector2f p) { position = p; }
    void move(sf::Vector2f delta) { position += delta; }
    void setScale(float value) { scale = value; }
    float getScale() const { return scale; }
    sf::IntRect getTextureRect() const { return region; }
    virtual sf::FloatRect getGlobalBounds() const {
        return {position.x, position.y, region.width * scale, region.height * scale};
    }
    bool collide(const GameObject& other) const {
        return getGlobalBounds().intersects(other.getGlobalBounds());
    }
};
