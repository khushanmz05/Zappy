#include "../../include/ui/Victoryscreen.hpp"
#include <cstdlib>
#include <cmath>

const sf::Color VictoryScreen::CONFETTI_COLORS[] = {
    sf::Color(255,  80,  80),
    sf::Color( 80, 200, 255),
    sf::Color(255, 220,  60),
    sf::Color(100, 255, 120),
    sf::Color(210, 100, 255),
    sf::Color(255, 160,  60),
};

VictoryScreen::VictoryScreen(sf::RenderWindow &window, const sf::Font &font)
    : _window(window), _font(font)
{}

void VictoryScreen::setWinner(const std::string &team)
{
    _winnerTeam   = team;
    _returnToMenu = false;
    _particles.clear();
}

void VictoryScreen::spawnParticles()
{
    for (int i = 0; i < 15; ++i) {
        Particle p;
        p.position = sf::Vector2f(static_cast<float>(rand() % 1280), -10.f);
        p.velocity = sf::Vector2f(
            (static_cast<float>(rand() % 200) - 100.f) / 60.f,
            static_cast<float>(rand() % 150 + 80) / 60.f
        );
        p.color = CONFETTI_COLORS[rand() % 6];
        p.maxLifetime = static_cast<float>(rand() % 3 + 2);
        p.lifetime = p.maxLifetime;
        _particles.push_back(p);
    }
}

void VictoryScreen::update(float dt)
{
    _spawnTimer += dt;
    if (_spawnTimer >= 0.1f) {
        spawnParticles();
        _spawnTimer = 0.f;
    }

    for (Particle &p : _particles) {
        p.position += p.velocity;
        p.lifetime -= dt;
    }

    std::vector<Particle> alive;
    for (const Particle &p : _particles) {
        if (p.lifetime > 0.f)
            alive.push_back(p);
    }
    _particles = alive;
}

void VictoryScreen::handleEvent(const sf::Event &event)
{
    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::Escape)
        _returnToMenu = true;

    if (event.type == sf::Event::MouseButtonPressed &&
        event.mouseButton.button == sf::Mouse::Left) {
        const float mx = static_cast<float>(event.mouseButton.x);
        const float my = static_cast<float>(event.mouseButton.y);
        if (mx >= 490.f && mx <= 790.f && my >= 480.f && my <= 550.f)
            _returnToMenu = true;
    }
}

void VictoryScreen::render()
{
    _window.clear(sf::Color(10, 10, 18));

    sf::RectangleShape confetti(sf::Vector2f(8.f, 8.f));
    for (const Particle &p : _particles) {
        const float alpha = (p.lifetime / p.maxLifetime) * 255.f;
        sf::Color c = p.color;
        c.a = static_cast<sf::Uint8>(alpha);
        confetti.setFillColor(c);
        confetti.setPosition(p.position);
        _window.draw(confetti);
    }

    sf::Text title;
    title.setFont(_font);
    title.setString("VICTORY!");
    title.setCharacterSize(90);
    title.setFillColor(sf::Color(255, 220, 60));
    title.setStyle(sf::Text::Bold);
    const sf::FloatRect tb = title.getLocalBounds();
    title.setPosition((1280.f - tb.width) / 2.f, 150.f);
    _window.draw(title);

    sf::Text winner;
    winner.setFont(_font);
    winner.setString("Team " + _winnerTeam + " wins!");
    winner.setCharacterSize(36);
    winner.setFillColor(sf::Color(200, 255, 200));
    const sf::FloatRect wb = winner.getLocalBounds();
    winner.setPosition((1280.f - wb.width) / 2.f, 310.f);
    _window.draw(winner);

    const sf::Vector2i mouse = sf::Mouse::getPosition(_window);
    const float mx = static_cast<float>(mouse.x);
    const float my = static_cast<float>(mouse.y);
    const bool hovered = mx >= 490.f && mx <= 790.f && my >= 480.f && my <= 550.f;

    sf::RectangleShape btn(sf::Vector2f(300.f, 70.f));
    btn.setPosition(490.f, 480.f);
    btn.setFillColor(hovered ? sf::Color(70, 70, 120) : sf::Color(40, 40, 80));
    btn.setOutlineThickness(2.f);
    btn.setOutlineColor(sf::Color(120, 120, 220));
    _window.draw(btn);

    sf::Text btnText;
    btnText.setFont(_font);
    btnText.setString("MAIN MENU");
    btnText.setCharacterSize(22);
    btnText.setFillColor(sf::Color::White);
    const sf::FloatRect bb = btnText.getLocalBounds();
    btnText.setPosition(490.f + (300.f - bb.width) / 2.f, 480.f + (70.f - bb.height) / 2.f - 4.f);
    _window.draw(btnText);

    _window.display();
}