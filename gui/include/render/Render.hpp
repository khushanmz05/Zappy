//
// Created by alexl on 11/06/2026.
//

#ifndef RENDER_HPP
#define RENDER_HPP

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/Text.hpp>
#include <deque>
#include <string>
#include "../controller/PlayerController.hpp"
#include "../model/World.hpp"

class Renderer {
public:
    Renderer(sf::RenderWindow &window, const World &world,
        const PlayerController &players);

    void render();
    void addDebugLine(const std::string &line);
    void setConnected(bool connected) { _connected = connected; }

private:
    void computeLayout();
    void renderMap();
    void renderResources();
    void renderPlayers();
    void renderDebugPanel();

    sf::RenderWindow &_window;
    const World &_world;
    const PlayerController &_players;
    float _tileSize = 0.f;
    float _offsetX = 0.f;
    float _offsetY = 0.f;
    bool _connected = true;

    sf::Font _font;
    std::deque<std::string> _debugLines;
    static const int MAX_DEBUG_LINES = 20;
};

#endif // RENDER_HPP