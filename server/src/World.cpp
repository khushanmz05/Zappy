//
// Created by alexl on 15/06/2026.
//

#include "../../common/include/World.hpp"

#include <random>

void World::resize(int width, int height)
{
    _width = width;
    _height = height;
    _tiles.assign(height, std::vector<Tile>(width));

    std::mt19937 rng(std::random_device{}());
    std::uniform_int_distribution<int> dist(0, 5);

    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile &tile = _tiles[y][x];
            tile.x = x;
            tile.y = y;
            for (int i = 0; i < 7; ++i)
                tile.resources[i] = dist(rng);
        }
    }
}

Tile &World::getTile(int x, int y)
{
    return _tiles[y][x];
}

const Tile &World::getTile(int x, int y) const
{
    return _tiles[y][x];
}