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

Tile &World::getTile(int x, int y)
{
    (void)index(x, y);
    return _tiles[static_cast<std::size_t>(y)]
        [static_cast<std::size_t>(x)];
}

const Tile &World::getTile(int x, int y) const
{
    (void)index(x, y);
    return _tiles[static_cast<std::size_t>(y)]
        [static_cast<std::size_t>(x)];
}

void World::addTeam(const std::string &name)
{
    for (const Team &team : _teams) {
        if (team.name == name)
            return;
    }
    _teams.push_back(Team{name});
}

void World::startIncantation(int x, int y)
{
    _incantations.insert({x, y});
}

void World::stopIncantation(int x, int y)
{
    _incantations.erase({x, y});
}

bool World::isIncanting(int x, int y) const
{
    return _incantations.count({x, y}) > 0;
}

std::size_t World::index(int x, int y) const
{
    if (!_initialized || x < 0 || y < 0
        || x >= _width || y >= _height)
        throw std::out_of_range("Tile coordinates out of range");
    return static_cast<std::size_t>(y * _width + x);
}
