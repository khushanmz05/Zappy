#include "../../include/model/World.hpp"

void World::resize(int width, int height)
{
    _width = width;
    _height = height;
    _initialized = width > 0 && height > 0;
    _tiles.resize(static_cast<std::size_t>(width * height));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile &tile = _tiles[static_cast<std::size_t>(y * width + x)];
            tile.x = x;
            tile.y = y;
            for (int i = 0; i < 7; ++i)
                tile.resources[i] = 0;
        }
    }
}

Tile &World::getTile(int x, int y)
{
    return _tiles[static_cast<std::size_t>(y * _width + x)];
}

const Tile &World::getTile(int x, int y) const
{
    return _tiles[static_cast<std::size_t>(y * _width + x)];
}