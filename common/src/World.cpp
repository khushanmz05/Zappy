#include "../include/World.hpp"
#include <algorithm>
#include <stdexcept>

void World::resize(int width, int height)
{
    _width = width;
    _height = height;
    _initialized = width > 0 && height > 0;
    if (!_initialized)
    {
        _tiles.clear();
        return;
    }
    _tiles.assign(static_cast<std::size_t>(height),
                  std::vector<Tile>(static_cast<std::size_t>(width)));
    for (int y = 0; y < height; ++y)
    {
        for (int x = 0; x < width; ++x)
        {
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
    for (const Team &team : _teams)
    {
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

void World::resetResources()
{
    if (!_initialized)
        return;

    for (int y = 0; y < _height; ++y)
    {
        for (int x = 0; x < _width; ++x)
        {
            Tile &tile = _tiles[static_cast<std::size_t>(y)]
                               [static_cast<std::size_t>(x)];
            for (int i = 0; i < 7; ++i)
                tile.resources[i] = 0;
        }
    }
}

int World::countResource(std::size_t resource) const
{
    if (!_initialized)
        throw std::out_of_range("World is not initialized");
    if (resource >= 7)
        throw std::out_of_range("Resource index out of range");

    int total = 0;
    for (int y = 0; y < _height; ++y)
    {
        for (int x = 0; x < _width; ++x)
            total += _tiles[static_cast<std::size_t>(y)]
                           [static_cast<std::size_t>(x)]
                               .resources[resource];
    }
    return total;
}

std::pair<int, int> World::addRandomResource(std::size_t resource,
                                             std::mt19937 &rng)
{
    if (!_initialized)
        throw std::out_of_range("World is not initialized");
    if (resource >= 7)
        throw std::out_of_range("Resource index out of range");

    std::uniform_int_distribution<int> xDistribution(0, _width - 1);
    std::uniform_int_distribution<int> yDistribution(0, _height - 1);
    int x = xDistribution(rng);
    int y = yDistribution(rng);
    Tile &tile = _tiles[static_cast<std::size_t>(y)]
                       [static_cast<std::size_t>(x)];
    ++tile.resources[resource];
    return {x, y};
}

std::vector<std::pair<int, int>> World::fillResources(
    const std::array<int, 7> &amounts, std::mt19937 &rng)
{
    resetResources();

    std::vector<std::pair<int, int>> changedTiles;
    for (std::size_t resource = 0; resource < amounts.size(); ++resource)
    {
        for (int amount = 0; amount < amounts[resource]; ++amount)
        {
            std::pair<int, int> tile = addRandomResource(resource, rng);
            if (std::find(changedTiles.begin(), changedTiles.end(), tile) == changedTiles.end())
                changedTiles.push_back(tile);
        }
    }
    return changedTiles;
}

std::vector<std::pair<int, int>> World::respawnResources(
    const std::array<int, 7> &targets, std::mt19937 &rng)
{
    std::vector<std::pair<int, int>> changedTiles;

    for (std::size_t resource = 0; resource < targets.size(); ++resource)
    {
        int current = countResource(resource);
        int needed = targets[resource] - current;
        for (int amount = 0; amount < needed; ++amount)
        {
            std::pair<int, int> tile = addRandomResource(resource, rng);
            if (std::find(changedTiles.begin(), changedTiles.end(), tile) == changedTiles.end())
                changedTiles.push_back(tile);
        }
    }
    return changedTiles;
}

std::size_t World::index(int x, int y) const
{
    if (!_initialized || x < 0 || y < 0 || x >= _width || y >= _height)
        throw std::out_of_range("Tile coordinates out of range");
    return static_cast<std::size_t>(y * _width + x);
}
