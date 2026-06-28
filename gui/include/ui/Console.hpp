#pragma once
#include <SFML/Graphics.hpp>
#include <deque>
#include <string>
#include <set>
#include <sstream>


class Console {
public:
    Console(sf::RenderWindow &window, const sf::Font &font);

    void handleEvent(const sf::Event &event);
    void render();
    void addLine(const std::string &line);

    bool isOpen() const { return _open; }
    bool hasCommand() const { return !_pendingCommand.empty(); }

    void addServerLine(const std::string &line);
    std::string popCommand();

private:
    sf::RenderWindow &_window;
    const sf::Font &_font;

    bool _open = false;
    std::string _input;
    std::string _pendingCommand;
    std::deque<std::string> _history;
    std::set<std::string> _sentCommands;

    static const int MAX_HISTORY = 15;
};