#pragma once
#include <SFML/Graphics.hpp>
#include "PlayerManager.hpp"
#include "Map.hpp"

class Renderer {
public:
    Renderer(sf::RenderWindow &window, const Map &map, const PlayerManager &players);
    ~Renderer() = default;

    void render();

private:
    sf::RenderWindow &_window;
    const Map &_map;
    const PlayerManager &_players;
    float _tileSize;
    float _offsetX;
    float _offsetY;
    void computeLayout();
    void renderMap();
    void renderResources();
    void renderPlayers();
};