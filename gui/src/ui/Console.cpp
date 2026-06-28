#include "../../include/ui/Console.hpp"

Console::Console(sf::RenderWindow &window, const sf::Font &font)
    : _window(window), _font(font)
{
}

std::string Console::popCommand()
{
    std::string cmd = _pendingCommand;
    std::istringstream iss(cmd);
    std::string prefix;
    iss >> prefix;
    _sentCommands.insert(prefix);
    _pendingCommand.clear();
    return cmd;
}

void Console::handleEvent(const sf::Event &event)
{
    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::F2) {
        _open = !_open;
        _input.clear();
        return;
    }

    if (!_open)
        return;

    if (event.type == sf::Event::KeyPressed) {
        if (event.key.code == sf::Keyboard::Return && !_input.empty()) {
            addLine("> " + _input);
            _pendingCommand = _input;
            _input.clear();
        } else if (event.key.code == sf::Keyboard::BackSpace && !_input.empty()) {
            _input.pop_back();
        } else if (event.key.code == sf::Keyboard::Escape) {
            _open = false;
            _input.clear();
        }
    }

    if (event.type == sf::Event::TextEntered) {
        const sf::Uint32 c = event.text.unicode;
        if (c >= 32 && c < 127)
            _input += static_cast<char>(c);
    }
}

void Console::addServerLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string prefix;
    iss >> prefix;
    if (_sentCommands.count(prefix) > 0) {
        addLine(line);
        _sentCommands.erase(prefix);
    }
}

void Console::render()
{
    if (!_open)
        return;

    sf::RectangleShape bg(sf::Vector2f(1280.f, 320.f));
    bg.setFillColor(sf::Color(10, 10, 15, 220));
    bg.setPosition(0.f, 0.f);
    _window.draw(bg);

    sf::RectangleShape sep(sf::Vector2f(1280.f, 2.f));
    sep.setFillColor(sf::Color(80, 80, 120));
    sep.setPosition(0.f, 320.f);
    _window.draw(sep);

    sf::Text line;
    line.setFont(_font);
    line.setCharacterSize(13);
    line.setFillColor(sf::Color(180, 220, 255));

    float y = 10.f;
    for (const std::string &entry : _history) {
        line.setString(entry);
        line.setPosition(10.f, y);
        _window.draw(line);
        y += 18.f;
    }

    sf::RectangleShape inputBg(sf::Vector2f(1280.f, 24.f));
    inputBg.setFillColor(sf::Color(20, 20, 40));
    inputBg.setPosition(0.f, 292.f);
    _window.draw(inputBg);

    sf::Text input;
    input.setFont(_font);
    input.setCharacterSize(13);
    input.setFillColor(sf::Color::White);
    input.setString("> " + _input + "_");
    input.setPosition(10.f, 295.f);
    _window.draw(input);

    sf::Text hint;
    hint.setFont(_font);
    hint.setCharacterSize(11);
    hint.setFillColor(sf::Color(80, 80, 100));
    hint.setString("F2: toggle  |  Enter: send  |  Esc: close");
    hint.setPosition(900.f, 296.f);
    _window.draw(hint);
}