//
// Created by alexl on 15/06/2026.
//

#include "../../include/render/Camera.hpp"

#include <SFML/Graphics/RenderWindow.hpp>

Camera::Camera(float width, float height)
    : _view(sf::FloatRect(0.f, 0.f, width, height))
{
}

void Camera::handleEvent(const sf::Event &event)
{
    if (event.type == sf::Event::MouseWheelScrolled) {
        if (event.mouseWheelScroll.delta > 0.f) {
            _zoom *= 0.9f;
        } else {
            _zoom *= 1.1f;
        }
        _view.setSize(1280.f * _zoom, 720.f * _zoom);
    }
}

void Camera::apply(sf::RenderWindow &window) const
{
    window.setView(_view);
}