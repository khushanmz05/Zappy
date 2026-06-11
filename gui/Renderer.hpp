#pragma once
#include <SFML/Graphics.hpp>
#include "Map.hpp"

class Renderer {
public:
    Renderer(sf::RenderWindow &window, const Map &map);
    ~Renderer() = default;

    void render();

private:
    sf::RenderWindow &_window;
    const Map &_map;
    float _tileSize;
    float _offsetX;
    float _offsetY;
    void computeLayout();
    void renderMap();
    void renderResources();
};