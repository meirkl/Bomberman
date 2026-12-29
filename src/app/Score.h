#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <string>

void enterScore(sf::RenderWindow& window, std::size_t points, bool won);
std::string rankedScores();
