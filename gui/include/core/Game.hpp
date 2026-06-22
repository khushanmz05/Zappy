//
// Created by alexl on 11/06/2026.
//

#ifndef GAME_HPP
#define GAME_HPP

#include <string>
#include <SFML/Audio/Music.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include "../controller/GuiProtocolParser.hpp"
#include "../controller/PlayerController.hpp"
#include "../controller/WorldController.hpp"
#include "../model/World.hpp"
#include "../network/NetworkClient.hpp"
#include "../render/Camera.hpp"
#include "../render/Render.hpp"

class Game {
public:
    Game(int port, const std::string &host);
    void run();

private:
    sf::RenderWindow _window;
    World _world;
    PlayerController _playerController;
    WorldController _worldController;
    GuiProtocolParser _parser;
    NetworkClient _networkClient;
    Camera _camera;
    Renderer _renderer;
    sf::Music _music;

    void loadMusic();
};

#endif //GAME_HPP
