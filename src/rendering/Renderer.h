#pragma once
#include "gameplay/Enemies.h"
#include "gameplay/Bomb.h"
#include "gameplay/Door.h"
#include "gameplay/Explosion.h"
#include "infrastructure/ResourceManager.h"
#include <SFML/Graphics.hpp>

class Renderer {
    sf::RenderWindow& window;
    unsigned tick;
    void sprite(const GameObject& obj, sf::IntRect frame, bool boss = false) const {
        sf::Sprite image(ResourceManager::getResource().getTexture(boss ? "master" : SPRITE_SHEET),
                         frame);
        image.setPosition(obj.getPosition());
        image.setScale(obj.getScale(), obj.getScale());
        window.draw(image);
    }
    int frame(int count, int duration = 24) const { return (tick % duration) * count / duration; }

  public:
    Renderer(sf::RenderWindow& window, unsigned tick) : window(window), tick(tick) {}
    void draw(const Robot& player, Direction direction) const {
        auto r = player.getTextureRect();
        if (player.dying())
            r = {20 * ((60 - player.dying()) % 24 * 7 / 24), 30, 20, 30};
        else if (direction != STAND) {
            constexpr int offsets[] = {80, 120, 60, 180, 0};
            r.left = offsets[direction] + frame(3) * 20;
        }
        sprite(player, r);
    }
    void draw(const Enemies& enemy) const {
        auto r = enemy.getTextureRect();
        bool boss = enemy.animation() == AnimationSet::Boss;
        bool ghost = enemy.animation() == AnimationSet::Ghost;
        if (enemy.dying() || enemy.injured()) {
            if (boss)
                r = {50 * frame(7), 50, 50, 50};
            else
                r.left = (ghost ? 40 : 160) + 20 * frame(5);
        } else if (boss)
            r.left = 50 * frame(15, 90);
        else if (ghost)
            r.left = 20 * frame(2);
        else
            r.left = (enemy.facing() == LEFT || enemy.facing() == DOWN ? 80 : 0) + 20 * frame(4);
        sprite(enemy, r, boss);
    }
    void draw(const Tile& tile) const {
        auto obj = tile.getObject();
        if (!obj)
            return;
        auto r = obj->getTextureRect();
        auto bomb = dynamic_cast<Bomb*>(obj);
        if (bomb)
            r.left += r.width * frame(3);
        if (auto flame = dynamic_cast<Explosion*>(obj))
            r.left += r.width * ((24 - flame->remaining()) / 6);
        if (dynamic_cast<Door*>(obj))
            r.left += r.width * frame(4);
        sprite(*obj, r);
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
