//
// Created by alexl on 11/06/2026.
//

#ifndef CAMERA_HPP
#define CAMERA_HPP

#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/View.hpp>
#include <SFML/System/Vector2.hpp>
#include <SFML/Window/Event.hpp>

class Camera {
public:
    Camera(float width = 1280.f, float height = 720.f);

    void handleEvent(const sf::Event &event);
    void apply(sf::RenderWindow &window) const;

private:
    sf::View _view;
    float _zoom = 1.f;
};
#endif //CAMERA_HPP
