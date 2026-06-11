#include "Core.hpp"
#include <sstream>
#include <iostream>
#include "PlayerManager.hpp"

Core::Core(int port, const std::string &host)
    : _window(sf::VideoMode(1280, 720), "Zappy GUI", sf::Style::Default)
{
    _window.setVerticalSyncEnabled(true);

    _network = std::make_unique<Network>(host, port);
    _map.init(_network->getMapWidth(), _network->getMapHeight());
    mockMapData(); //constructor for mock
    mockPlayerData(); //constructor mock
    _renderer = std::make_unique<Renderer>(_window, _map, _players);
}

void Core::parseServerLine(const std::string &line)
{
    _map.parseLine(line);
    _players.parseLine(line);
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

// TODO: remove mockMapData() and mockPlayerData() once server implements
// the GUI protocol (bct, pnw, ppo, plv, pin responses)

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

void Core::mockPlayerData()
{
    _players.parseLine("pnw #1 2 3 1 1 team1");
    _players.parseLine("pnw #2 5 5 2 2 team1");
    _players.parseLine("pnw #3 7 1 3 1 team2");
    _players.parseLine("pnw #4 1 8 4 3 team2");
}