#pragma once
#include <SFML/Graphics.hpp>
#include <SFML/Network.hpp>
#include <string>

class Core {
public: 
    Core(int port, const std::string &host);
    ~Core() = default;

    void run();
private:
    int _port;
    std::string _host;
    sf::RenderWindow _window;
    sf::TcpSocket _socket;
    int _mapWidth;
    int _mapHeight;
    float _tileSize;
    void computeTileSize();
    void connectToServer();
    void handleEvents();
    void renderMap();
    void render();
};