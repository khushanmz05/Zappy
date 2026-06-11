#pragma once
#include <SFML/Graphics.hpp>
#include <memory>
#include "Network.hpp"
#include "Map.hpp"
#include "Renderer.hpp"
#include "PlayerManager.hpp"


class Core {
public:
    Core(int port, const std::string &host);
    ~Core() = default;

    void run();

private:
    sf::RenderWindow _window;
    std::unique_ptr<Network> _network;
    Map _map;
    std::unique_ptr<Renderer> _renderer;
    PlayerManager _players;
    void mockMapData();
    void handleEvents();
    void mockPlayerData();
    void parseServerLine(const std::string &line);
};