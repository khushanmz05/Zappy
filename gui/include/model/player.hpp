//
// Created by alexl on 11/06/2026.
//

#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <string>
#include "tile.hpp"

enum class Orientation {
    North = 1,
    East = 2,
    South = 3,
    West = 4
};

struct Player {
    int id = 0;
    std::string team;
    int x = 0;
    int y = 0;
    Orientation orientation = Orientation::North;
    int level = 1;
    int inventory[7] = {0}; // food, linemate, deraumere, sibur, mendiane, phiras, thystame
    bool alive = true;
    bool incanting = false;
};

#endif //PLAYER_HPP
