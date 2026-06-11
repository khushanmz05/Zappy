#include "Core.hpp"
#include <iostream>
#include <stdexcept>

static const unsigned int WIN_W = 1280;
static const unsigned int WIN_H = 720;
static const float PADDING = 40.f;

Core::Core(int port, const std::string &host)
    : _port(port), _host(host),
      _window(sf::VideoMode(WIN_W, WIN_H), "Zappy GUI", sf::Style::Default),
      _mapWidth(0), _mapHeight(0), _tileSize(0.f)
{
    _window.setVerticalSyncEnabled(true);
    connectToServer();
    computeTileSize();
}

void Core::connectToServer()
{
    if(_socket.connect(_host, _port) != sf::Socket::Done)
        throw std::runtime_error("Cannot connect to " + _host + ":" + std::to_string(_port));

    _socket.setBlocking(true);

    char buf[128] = {};
    std::size_t received = 0;
    _socket.receive(buf, sizeof(buf) - 1, received);
    std::string welcome (buf, received);
    if (welcome.find("WELCOME") == std::string::npos)
        throw std::runtime_error("Expected WELCOME, got " + welcome);

    std::string id = "GRAPHIC\n";
    _socket.send(id.c_str(), id.size());

    char buf2[128] = {};
    _socket.receive(buf2, sizeof(buf2) - 1, received);
    if (sscanf(buf2, "msz %d %d", &_mapWidth, &_mapHeight) != 2)
        throw std::runtime_error("Expected msz, got: " + std::string(buf2));
    
    std::cout << "Connected - map " << _mapWidth << "x" << _mapHeight << "\n";
    _socket.setBlocking(false);
}

void Core::computeTileSize()
{
    float availW = WIN_W - PADDING * 2;
    float availH = WIN_H - PADDING * 2;
    float byW = availW / _mapWidth;
    float byH = availH / _mapHeight;
    _tileSize = std::min(byW, byH);
}

void Core::run()
{
    while (_window.isOpen()) {
        handleEvents();
        render();
    }
}

void Core::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        if(event.type == sf::Event::Closed)
            _window.close();
        if(event.type == sf::Event::KeyPressed && 
           event.key.code == sf::Keyboard::Escape)
           _window.close();
    }
}

void Core::renderMap()
{
    float totalW = _tileSize * _mapWidth;
    float totalH = _tileSize * _mapWidth;
    float offsetX = (WIN_H - totalW) / 2.f;
    float offsetY = (WIN_H - totalH) / 2.f;

    sf::RectangleShape tile(sf::Vector2f(_tileSize - 1.f, _tileSize - 1.f));

    for(int y = 0; y < _mapHeight; ++y) {
        for (int x = 0; x < _mapWidth; ++x) {
            tile.setPosition(offsetX +  x * _tileSize, offsetY + y * _tileSize);
            tile.setFillColor(sf::Color(35, 35, 42));
            tile.setOutlineThickness(1.f);
            tile.setOutlineColor(sf::Color(60, 60, 75));
            _window.draw(tile);
        }
    }
}

void Core::render()
{
    _window.clear(sf::Color(18, 18, 22));
    renderMap();
    _window.display();
}