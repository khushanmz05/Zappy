//
// Created by alexl on 11/06/2026.
//

#ifndef TILE_HPP
#define TILE_HPP

#include <array>
#include <cstddef>

enum class ResourceType : std::size_t {
    Food = 0,
    Linemate,
    Deraumere,
    Sibur,
    Mendiane,
    Phiras,
    Thystame,
    Count
};

struct Tile {
    int x = 0;
    int y = 0;
    std::array<int, static_cast<std::size_t>(ResourceType::Count)> resources{};
};

#endif // TILE_HPP