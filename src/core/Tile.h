#pragma once
#include "gameplay/StaticObject.h"
#include "core/Utilities.h"

#include <SFML/Graphics/Rect.hpp>
#include <memory>
struct Tile {
    explicit Tile(const sf::FloatRect& rect, std::unique_ptr<StaticObject>&& object = nullptr);
    sf::Vector2f getPosition() const;
    bool isEmpty() const;
    void setObject(std::unique_ptr<StaticObject>&& object);
    StaticObject* getObject() const;
    sf::FloatRect getRect() const;
    void update(std::mt19937& random);
    static bool isPrime(unsigned val);
    sf::FloatRect m_rect;
    std::unique_ptr<StaticObject> m_staticObject;
};
