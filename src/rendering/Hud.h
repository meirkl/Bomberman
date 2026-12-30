#pragma once
class ResourceManager;
#include "rendering/GameLayout.h"
#include "core/Simulation.h"
#include <SFML/Graphics.hpp>

class Hud {
    sf::VertexArray terrain{sf::PrimitiveType::Triangles};
    sf::FloatRect cachedMap;
    unsigned cachedTick = 0;
    void minimap(sf::RenderTarget&, const Simulation&, const GameLayout&);

  public:
    void resetTerrain() { terrain.clear(); }
    void draw(const ResourceManager& resources, sf::RenderTarget&, const Simulation&, const GameLayout&);
    void title(const ResourceManager& resources, sf::RenderWindow&, const GameLayout&,
               const Simulation&);
};
