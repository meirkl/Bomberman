#pragma once
#include <SFML/Graphics/RenderWindow.hpp>

struct Session;
void enterScore(sf::RenderWindow& window, const Session& session, bool won);
