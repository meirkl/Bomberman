#pragma once
#include "app/MenuLayout.h"
#include <SFML/Graphics.hpp>

namespace arcade {
void panel(sf::RenderTarget&, sf::FloatRect, float cut, sf::Color top, sf::Color bottom);
void label(const sf::Font& font, sf::RenderTarget&, float scale, const sf::String&, float x, float y,
           float height, sf::Color, bool centered = false);
enum Action { Play, Continue, Levels, Scores, Help, Quit, Back };
void artwork(sf::RenderTarget&, const sf::Texture&, const MenuLayout&);
void button(const sf::Font& font, sf::RenderTarget&, const MenuLayout&, Action, sf::FloatRect,
            float focus, bool pressed, size_t unlocked = 1);
void legend(const sf::Font& font, sf::RenderTarget&, const MenuLayout&);
void label(const sf::Font& font, sf::RenderTarget&, const MenuLayout&, const sf::String&, float x,
           float y, float height, sf::Color, bool centered = false);
} // namespace arcade
