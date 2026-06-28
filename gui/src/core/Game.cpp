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
    , _menu(_window, _renderer.getFont())
    , _victoryScreen(_window, _renderer.getFont())
    , _state(GameState::Menu)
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

void Game::runMenu()
{
    while (_window.isOpen() && _state == GameState::Menu) {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();
            _menu.handleEvent(event);
        }

        if (_menu.shouldQuit())
            _window.close();
        if (_menu.shouldPlay()) {
            _menu.reset();
            _state = GameState::Playing;
        }

    _menu.render();
    sf::sleep(sf::milliseconds(5));
    }
}

void Game::runGame()
{
    bool wasConnected = true;

    while (_window.isOpen() && _state == GameState::Playing) {
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();
           
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left)
                _renderer.handleClick(_window,
                    sf::Vector2i(event.mouseButton.x, event.mouseButton.y),
                    _camera.getView());
            _camera.handleEvent(event);
        }

        std::string winner;
        _networkClient.receive([&](const std::string &line) {
            _parser.parseLine(line);
            _renderer.addDebugLine(line);
            if (line.substr(0, 3) == "seg") {
                std::istringstream iss(line);
                std::string cmd;
                iss >> cmd >> winner;
            }
        });

        if (!winner.empty()) {
            _state = GameState::Victory;
            runVictory(winner);
            return;
        }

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


void Game::runVictory(const std::string &winner)
{
    std::cout << "setting winner: " << winner << "\n";
    _victoryScreen.setWinner(winner);
    std::cout << "winner set\n";
    sf::Clock clock;
    std::cout << "entering victory loop\n";

    while (_window.isOpen()) {
        const float dt = clock.restart().asSeconds();

        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();
            _victoryScreen.handleEvent(event);
        }

        if (_victoryScreen.shouldReturnToMenu()) {
            _state = GameState::Menu;
            return;
        }

        _victoryScreen.update(dt);
        _victoryScreen.render();
    }
}

void Game::run()
{
    bool wasConnected = true;

    while (_window.isOpen()) {
        switch (_state) {
            case GameState::Menu:
                runMenu();
                break;
            case GameState::Playing:
                runGame();
                break;
            case GameState::Victory:
                runVictory("");
                break;
        }
        sf::Event event;
        while (_window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                _window.close();
            if (event.type == sf::Event::MouseButtonPressed &&
                event.mouseButton.button == sf::Mouse::Left) {
                _renderer.handleClick(_window, sf::Vector2i(event.mouseButton.x, event.mouseButton.y), _camera.getView());
            }
            if (event.type == sf::Event::KeyPressed && event.key.code == sf::Keyboard::Tab) {
                _renderer.toggleDebugPanel();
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