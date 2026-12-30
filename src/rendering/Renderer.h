#pragma once
#include "gameplay/Enemies.h"
#include "gameplay/Bomb.h"
#include "gameplay/Door.h"
#include "gameplay/Explosion.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Graphics.hpp>

class Renderer {
    const ResourceManager& resources;
    sf::RenderWindow& window;
    unsigned tick;
    void sprite(const GameObject& obj, SpriteId id, unsigned time) const {
        auto image = resources.sprite(id, time);
        const auto rect = image.getTextureRect();
        image.setPosition(obj.getPosition());
        image.setScale({obj.size().x / rect.size.x, obj.size().y / rect.size.y});
        window.draw(image);
    }

  public:
    Renderer(const ResourceManager& assets, sf::RenderWindow& window, unsigned tick)
        : resources(assets), window(window), tick(tick) {}
    void draw(const Robot& player, Direction direction) const {
        constexpr SpriteId walk[] = {SpriteId::Idle,      SpriteId::WalkUp,   SpriteId::WalkDown,
                                     SpriteId::WalkRight, SpriteId::WalkLeft, SpriteId::Idle};
        if (player.dying())
            sprite(player, SpriteId::Death, Robot::deathTicks - player.dying());
        else
            sprite(player, walk[direction], tick);
    }
    void draw(const Enemies& enemy) const { sprite(enemy, enemy.activeSprite(), tick); }
    void draw(const Tile& tile) const {
        auto obj = tile.getObject();
        if (!obj)
            return;
        if (auto flame = dynamic_cast<Explosion*>(obj))
            sprite(*obj, flame->activeSprite(), flame->age());
        else
            sprite(*obj, obj->spriteId(), tick);
        auto bomb = dynamic_cast<Bomb*>(obj);
        if (bomb && bomb->remaining() <= 30 && (bomb->remaining() / 4) % 2 == 0) {
            sf::CircleShape pulse(23.f);
            pulse.setPosition(tile.getPosition() + sf::Vector2f(2, 2));
            pulse.setFillColor({255, 73, 35, 145});
            pulse.setOutlineColor({255, 219, 117});
            pulse.setOutlineThickness(3);
            window.draw(pulse);
        }
    }
};
