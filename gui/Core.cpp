#include "Core.hpp"

Core::Core(int port, const std::string &host)
    : _port(port), _host(host),
      _window(sf::VideoMode(1280, 720), "Zappy GUI",
              sf::Style::Default)
{
    _window.setVerticalSyncEnabled(true);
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