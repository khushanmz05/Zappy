#include "Core.hpp"
#include <sstream>
#include <iostream>

Core::Core(int port, const std::string &host)
    : _window(sf::VideoMode(1280, 720), "Zappy GUI", sf::Style::Default)
{
    _window.setVerticalSyncEnabled(true);

    _network = std::make_unique<Network>(host, port);
    _map.init(_network->getMapWidth(), _network->getMapHeight());
    mockMapData();
    _renderer = std::make_unique<Renderer>(_window, _map);
}

void Core::parseServerLine(const std::string &line)
{
    _map.parseLine(line);
}

void Core::run()
{
    while (_window.isOpen()) {
        _network->receive([&](const std::string &line) {
            parseServerLine(line);
        });
        handleEvents();
        _renderer->render();
    }
}

void Core::handleEvents()
{
    sf::Event event;
    while (_window.pollEvent(event)) {
        if (event.type == sf::Event::Closed)
            _window.close();
        if (event.type == sf::Event::KeyPressed &&
            event.key.code == sf::Keyboard::Escape)
            _window.close();
    }
}

void Core::mockMapData()
{
    for (int y = 0; y < _map.getHeight(); ++y) {
        for (int x = 0; x < _map.getWidth(); ++x) {
            std::string line = "bct " +
                std::to_string(x) + " " + std::to_string(y) + " " +
                std::to_string(rand() % 3) + " " +
                std::to_string(rand() % 2) + " " +
                std::to_string(rand() % 2) + " " +
                std::to_string(rand() % 2) + " " +
                std::to_string(rand() % 2) + " " +
                std::to_string(rand() % 2) + " " +
                std::to_string(rand() % 2);
            _map.parseLine(line);
        }
    }
}