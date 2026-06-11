#include "Renderer.hpp"
#include <algorithm>
#include <iostream>

static const float WIN_W = 1280.f;
static const float WIN_H = 720.f;
static const float PADDING = 40.f;

static const sf::Color RESOURCE_COLORS[7] = {
    sf::Color(255, 200, 60),  // food      — yellow
    sf::Color(160, 210, 255),  // linemate  — light blue
    sf::Color(100, 220, 120),  // deraumere — green
    sf::Color(210, 120, 255),  // sibur     — purple
    sf::Color(255, 140, 80),  // mendiane  — orange
    sf::Color(80, 200, 220),  // phiras    — cyan
    sf::Color(255, 80, 80),  // thystame  — red
};

Renderer::Renderer(sf::RenderWindow &window, const Map &map, const PlayerManager &players)
    : _window(window), _map(map), _players(players),
      _tileSize(0.f), _offsetX(0.f), _offsetY(0.f)
{
    computeLayout();
}

void Renderer::computeLayout()
{
    float availW = WIN_W - PADDING * 2;
    float availH = WIN_H - PADDING * 2;
    _tileSize = std::min(availW / _map.getWidth(), availH / _map.getHeight());
    _offsetX = (WIN_W - _tileSize * _map.getWidth())  / 2.f;
    _offsetY = (WIN_H - _tileSize * _map.getHeight()) / 2.f;
}

void Renderer::render()
{
    _window.clear(sf::Color(18, 18, 22));
    renderMap();
    renderResources();
    renderPlayers();
    _window.display();
}

void Renderer::renderMap()
{
    sf::RectangleShape tile(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));
    tile.setFillColor(sf::Color(35, 35, 42));
    tile.setOutlineThickness(1.f);
    tile.setOutlineColor(sf::Color(60, 60, 75));

    for (int y = 0; y < _map.getHeight(); ++y) {
        for (int x = 0; x < _map.getWidth(); ++x) {
            tile.setPosition(_offsetX + x * _tileSize, _offsetY + y * _tileSize);
            _window.draw(tile);
        }
    }
}

void Renderer::renderResources()
{
    sf::CircleShape circle;

    for (int y = 0; y < _map.getHeight(); ++y) {
        for (int x = 0; x < _map.getWidth(); ++x) {
            const Tile &t = _map.getTile(x, y);
            std::cout << "tile 0,0: food=" << t.food << " linemate=" << t.linemate << "\n";
            int counts[7] = { t.food, t.linemate, t.deraumere,
                               t.sibur, t.mendiane, t.phiras, t.thystame };

            float tx = _offsetX + x * _tileSize + 2.f;
            float ty = _offsetY + y * _tileSize + 2.f;
            float dot = 4.f;
            int   col = 0;

            for (int r = 0; r < 7; ++r) {
                if (counts[r] <= 0) continue;
                circle.setRadius(dot);
                circle.setFillColor(RESOURCE_COLORS[r]);
                circle.setPosition(tx + col * (dot * 2.f + 2.f), ty);
                _window.draw(circle);
                ++col;
            }
        }
    }
}

void Renderer::renderPlayers()
{
    float radius = _tileSize * 0.3f;
    sf::CircleShape circle(radius);
    circle.setOutlineThickness(2.f);
    circle.setOutlineColor(sf::Color::White);

    for (const auto &[id, player] : _players.getPlayers()) {
        sf::Color color = const_cast<PlayerManager &>(_players).getTeamColor(player.team);
        float cx = _offsetX + player.x * _tileSize + _tileSize / 2.f - radius;
        float cy = _offsetY + player.y * _tileSize + _tileSize / 2.f - radius;
        circle.setFillColor(color);
        circle.setPosition(cx, cy);
        _window.draw(circle);
    }
}