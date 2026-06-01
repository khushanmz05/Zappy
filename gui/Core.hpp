#pragma once
#include <SFML/Graphics.hpp>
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
    void handleEvents();
    void render();
};