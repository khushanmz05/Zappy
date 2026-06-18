//
// Created by alexl on 11/06/2026.
//

#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <array>
#include <cstddef>
#include <string>
#include "tile.hpp"

struct Player {
    int id = -1;
    int x = 0;
    int y = 0;
    int orientation = 1;
    int level = 1;
    std::string team;
    std::array<int, static_cast<std::size_t>(ResourceType::Count)> inventory{};
    bool alive = true;
    bool incanting = false;
};

#endif // PLAYER_HPP