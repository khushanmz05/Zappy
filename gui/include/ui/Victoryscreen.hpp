#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

struct Particle {
    sf::Vector2f position;
    sf::Vector2f velocity;
    sf::Color color;
    float lifetime;
    float maxLifetime;
};

class VictoryScreen {
public:
    VictoryScreen(sf::RenderWindow &window, const sf::Font &font);

    void setWinner(const std::string &team);
    void update(float dt);
    void handleEvent(const sf::Event &event);
    void render();

    bool shouldReturnToMenu() const { return _returnToMenu; }

private:
    void spawnParticles();

    sf::RenderWindow &_window;
    const sf::Font &_font;
    std::string _winnerTeam;
    std::vector<Particle> _particles;
    float _spawnTimer = 0.f;
    bool _returnToMenu = false;

    static const sf::Color CONFETTI_COLORS[];
};