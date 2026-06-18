//
// Created by alexl on 11/06/2026.
//

#ifndef RENDER_HPP
#define RENDER_HPP

#include <SFML/Graphics.hpp>
#include "../controller/playercontroller.hpp"
#include "../model/world.hpp"

class Renderer {
public:
    Renderer(sf::RenderWindow &window, const World &world, const PlayerController &players);

    void render();

private:
    void computeLayout();
    void renderMap();
    void renderResources();
    void renderPlayers();

    sf::RenderWindow &_window;
    const World &_world;
    const PlayerController &_players;
    float _tileSize = 0.f;
    float _offsetX = 0.f;
    float _offsetY = 0.f;
};

#endif //RENDER_HPP
