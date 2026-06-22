//
// Created by alexl on 15/06/2026.
//

#include "../../include/core/Game.hpp"

#include <SFML/System/Sleep.hpp>
#include <SFML/Window/Event.hpp>
#include <iostream>
 
Game::Game(int port, const std::string &host)
    : _window(sf::VideoMode(1280, 720), "zappy_gui")
    , _world()
    , _playerController()
    , _worldController(_world)
    , _parser(_worldController, _playerController)
    , _networkClient(host, port)
    , _camera(1280.f, 720.f)
    , _renderer(_window, _world, _playerController)
{
    _window.setFramerateLimit(60);
    loadMusic();
    _networkClient.drainInitialData([this](const std::string &line) {
        _parser.parseLine(line);
    });
}

void Game::loadMusic()
{
    if (!_music.openFromFile("gui/assets/music/background.wav")) {
        std::cerr << "GUI: failed to load background music\n";
        return;
    }
    _music.setLoop(true);
    _music.setVolume(18.0f);
    _music.play();
}

void Game::run()
{
    bool wasConnected = true;

    while (_window.isOpen()) {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();
            while (_window.pollEvent(event)) {
                if (event.type == sf::Event::Closed)
                    _window.close();
                if (event.type == sf::Event::MouseButtonPressed &&
                    event.mouseButton.button == sf::Mouse::Left) {
                    _renderer.handleClick(_window, sf::Vector2i(event.mouseButton.x, event.mouseButton.y), _camera.getView());
                }
            }
            _camera.handleEvent(event);     
        }

        _networkClient.receive([this](const std::string &line) {
            _parser.parseLine(line);
            _renderer.addDebugLine(line);
        });

        if (wasConnected && !_networkClient.isConnected()) {
            wasConnected = false;
            _renderer.setConnected(false);
            _renderer.addDebugLine(">> SERVER DISCONNECTED");
        }

        _camera.update();
        _camera.apply(_window);
        _renderer.render();
        sf::sleep(sf::milliseconds(5));
    }
}