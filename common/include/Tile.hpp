//
// Created by alexl on 11/06/2026.
//

#ifndef TILE_HPP
#define TILE_HPP

#include "Resource.hpp"

struct Tile {
    int x = 0;
    int y = 0;
    int resources[Resource::COUNT] = {0};
};

#endif // TILE_HPP