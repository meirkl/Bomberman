#pragma once
#include "rendering/GameLayout.h"
#include "core/Simulation.h"
#include <SFML/Graphics.hpp>

class Hud {
    sf::VertexArray terrain{sf::Quads};
    void minimap(sf::RenderTarget&, const Simulation&, const GameLayout&);

  public:
    void draw(sf::RenderTarget&, const Simulation&, const GameLayout&);
    void title(sf::RenderWindow&, const GameLayout&, const std::string&);
};
