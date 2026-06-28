#include "../../../common/include/World.hpp"

#include <stdexcept>

void World::resize(int width, int height)
{
    _width = width;
    _height = height;
    _initialized = width > 0 && height > 0;
    if (!_initialized) {
        _tiles.clear();
        return;
    }
    _tiles.assign(static_cast<std::size_t>(height),
        std::vector<Tile>(static_cast<std::size_t>(width)));
    for (int y = 0; y < height; ++y) {
        for (int x = 0; x < width; ++x) {
            Tile &tile = _tiles[static_cast<std::size_t>(y)]
                [static_cast<std::size_t>(x)];

            tile.x = x;
            tile.y = y;
        }
    }
}