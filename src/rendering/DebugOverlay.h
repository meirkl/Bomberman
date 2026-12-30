#pragma once
#include <SFML/Graphics/Font.hpp>
#include "core/Simulation.h"
#include <SFML/Graphics/RenderWindow.hpp>
void drawDebug(const sf::Font& font, sf::RenderWindow&, const Simulation&, float fps);
