#pragma once
#include "app/MenuLayout.h"
#include <SFML/Graphics.hpp>

namespace arcade {
enum Action { Play, Scores, Help, Quit, Back };
void artwork(sf::RenderTarget&, const sf::Texture&, const MenuLayout&);
void button(sf::RenderTarget&, const MenuLayout&, Action, sf::FloatRect, float focus, bool pressed);
void legend(sf::RenderTarget&, const MenuLayout&);
void label(sf::RenderTarget&, const MenuLayout&, const sf::String&, float x, float y, float height,
           sf::Color, bool centered = false);
} // namespace arcade
