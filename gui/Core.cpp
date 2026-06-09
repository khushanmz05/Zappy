#include "Core.hpp"
#include <iostream>
#include <stdexcept>

Core::Core(int port, const std::string &host)
    : _port(port), _host(host),
      _window(sf::VideoMode(1280, 720), "Zappy GUI", sf::Style::Default),
      _mapWidth(0), _mapHeight(0)
{
    _window.setVerticalSyncEnabled(true);
    connectToServer();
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

void Core::render()
{
    _window.clear(sf::Color(18, 18, 22));
    _window.display();
}