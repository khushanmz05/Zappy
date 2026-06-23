#pragma once
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/Keyboard.hpp>

class Camera {
public:
    Camera(float width = 1280.f, float height = 720.f);

    void handleEvent(const sf::Event &event);
    void update();
    void apply(sf::RenderWindow &window) const;
    void reset();
    const sf::View &getView() const { return _view; }

private:
    sf::View _view;
    sf::Vector2f screenToWorld(const sf::RenderWindow &window, const sf::Vector2i &screenPos) const;
    float _zoom      = 1.f;
    float _moveSpeed = 5.f;

    static constexpr float MIN_ZOOM = 0.3f;
    static constexpr float MAX_ZOOM = 3.f;
    
};