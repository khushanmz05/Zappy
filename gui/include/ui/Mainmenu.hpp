#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class MainMenu {
public:
    MainMenu(sf::RenderWindow &window, const sf::Font &font);

    void handleEvent(const sf::Event &event);
    void render();

    bool shouldPlay() const { return _play; }
    bool shouldQuit() const { return _quit; }
    void reset() { _play = false; _quit = false; }

private:
    void drawButton(const std::string &label, float x, float y, float w, float h, bool hovered);

    sf::RenderWindow &_window;
    const sf::Font   &_font;
    bool _play = false;
    bool _quit = false;
};