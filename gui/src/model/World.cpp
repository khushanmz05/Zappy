#include "../../include/model/world.hpp"

#include <stdexcept>

void World::resize(int width, int height)
{
    if (width <= 0 || height <= 0) {
        throw std::runtime_error("Invalid world size");
    }
    _width = width;
    _height = height;
    _initialized = true;
    _tiles.clear();
    _tiles.resize(static_cast<std::size_t>(width * height));
    for (int y = 0; y < _height; ++y) {
        for (int x = 0; x < _width; ++x) {
            Tile &tile = _tiles[index(x, y)];
            tile.x = x;
            tile.y = y;
            tile.resources.fill(0);
        }
    }
}

Tile &World::getTile(int x, int y)
{
    return _tiles.at(index(x, y));
}

const Tile &World::getTile(int x, int y) const
{
    return _tiles.at(index(x, y));
}

void World::addTeam(const std::string &name)
{
    for (const Team &team : _teams) {
        if (team.name == name) {
            return;
        }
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
    if (!_initialized || x < 0 || y < 0 || x >= _width || y >= _height) {
        throw std::out_of_range("Tile coordinates out of range");
    }
    return static_cast<std::size_t>(y * _width + x);
}