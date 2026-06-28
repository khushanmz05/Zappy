#include "../../include/ui/Mainmenu.hpp"

MainMenu::MainMenu(sf::RenderWindow &window, const sf::Font &font)
    : _window(window), _font(font)
{}

void MainMenu::drawButton(const std::string &label, float x, float y, float w, float h, bool hovered)
{
    sf::RectangleShape btn(sf::Vector2f(w, h));
    btn.setPosition(x, y);
    btn.setFillColor(hovered ? sf::Color(70, 70, 120) : sf::Color(40, 40, 80));
    btn.setOutlineThickness(2.f);
    btn.setOutlineColor(sf::Color(120, 120, 220));
    _window.draw(btn);

    sf::Text text;
    text.setFont(_font);
    text.setString(label);
    text.setCharacterSize(22);
    text.setFillColor(sf::Color::White);
    const sf::FloatRect bounds = text.getLocalBounds();
    text.setPosition(x + (w - bounds.width) / 2.f, y + (h - bounds.height) / 2.f - 4.f);
    _window.draw(text);
}

void MainMenu::handleEvent(const sf::Event &event)
{
    if (event.type != sf::Event::MouseButtonPressed ||
        event.mouseButton.button != sf::Mouse::Left)
        return;

    const float mx = static_cast<float>(event.mouseButton.x);
    const float my = static_cast<float>(event.mouseButton.y);

    if (mx >= 490.f && mx <= 790.f && my >= 320.f && my <= 390.f)
        _play = true;
    if (mx >= 490.f && mx <= 790.f && my >= 420.f && my <= 490.f)
        _quit = true;
}

void MainMenu::render()
{
    _window.clear(sf::Color(12, 12, 20));

    // title
    sf::Text title;
    title.setFont(_font);
    title.setString("ZAPPY");
    title.setCharacterSize(80);
    title.setFillColor(sf::Color(100, 200, 255));
    title.setStyle(sf::Text::Bold);
    const sf::FloatRect tb = title.getLocalBounds();
    title.setPosition((1280.f - tb.width) / 2.f, 160.f);
    _window.draw(title);

    sf::Text sub;
    sub.setFont(_font);
    sub.setString("A tribute to Zaphod Beeblebrox");
    sub.setCharacterSize(18);
    sub.setFillColor(sf::Color(120, 120, 160));
    const sf::FloatRect sb = sub.getLocalBounds();
    sub.setPosition((1280.f - sb.width) / 2.f, 270.f);
    _window.draw(sub);

    const sf::Vector2i mouse = sf::Mouse::getPosition(_window);
    const float mx = static_cast<float>(mouse.x);
    const float my = static_cast<float>(mouse.y);

    drawButton("PLAY", 490.f, 320.f, 300.f, 70.f,
               mx >= 490.f && mx <= 790.f && my >= 320.f && my <= 390.f);
    drawButton("QUIT", 490.f, 420.f, 300.f, 70.f,
               mx >= 490.f && mx <= 790.f && my >= 420.f && my <= 490.f);

    _window.display();
}