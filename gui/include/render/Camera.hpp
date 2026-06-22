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

private:
    sf::View _view;
    float    _zoom      = 1.f;
    float    _moveSpeed = 5.f;

    static constexpr float MIN_ZOOM = 0.3f;
    static constexpr float MAX_ZOOM = 3.f;
};