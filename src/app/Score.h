#pragma once
class ResourceManager;
#include <SFML/Graphics/RenderWindow.hpp>

struct Session;
void enterScore(const ResourceManager& resources, sf::RenderWindow& window, const Session& session,
                bool won);
