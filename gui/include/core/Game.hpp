//
// Created by alexl on 11/06/2026.
//

#ifndef GAME_HPP
#define GAME_HPP

#include <string>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Window/VideoMode.hpp>
#include "../controller/GuiProtocolParser.hpp"
#include "../controller/playercontroller.hpp"
#include "../controller/WorldController.hpp"
#include "../model/world.hpp"
#include "../network/networkclient.hpp"
#include "../render/camera.hpp"
#include "../render/render.hpp"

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
};

#endif //GAME_HPP
