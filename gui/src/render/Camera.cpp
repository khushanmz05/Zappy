//
// Created by alexl on 15/06/2026.
//

#include "../../include/render/Camera.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

Camera::Camera(float width, float height)
    : _view(sf::FloatRect(0.f, 0.f, width, height))
{
}

void Camera::reset()
{
    _zoom = 1.f;
    _view.setSize(1280.f, 720.f);
    _view.setCenter(640.f, 360.f);
}

void Camera::handleEvent(const sf::Event &event)
{
    if (event.type == sf::Event::MouseWheelScrolled) {
        float factor = (event.mouseWheelScroll.delta > 0.f) ? 0.9f : 1.1f;
        float newZoom = _zoom * factor;

        if (newZoom < MIN_ZOOM || newZoom > MAX_ZOOM)
            return;

        _zoom = newZoom;
        _view.setSize(1280.f * _zoom, 720.f * _zoom);
    }

    if (event.type == sf::Event::KeyPressed &&
        event.key.code == sf::Keyboard::R) {
        reset();
    }
}

void Camera::update()
{
    sf::Vector2f move(0.f, 0.f);

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)  ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::A))
        move.x -= _moveSpeed * _zoom;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::D))
        move.x += _moveSpeed * _zoom;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)    ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::W))
        move.y -= _moveSpeed * _zoom;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)  ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::S))
        move.y += _moveSpeed * _zoom;

    _view.move(move);
}

sf::Vector2f Camera::screenToWorld(const sf::RenderWindow &window, const sf::Vector2i &screenPos) const
{
    return window.mapPixelToCoords(screenPos, _view);
}

void Camera::apply(sf::RenderWindow &window) const
{
    window.setView(_view);
}