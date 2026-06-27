#include "World.hpp"

#include <algorithm>
#include <stdexcept>

World::World()
    : _rng(std::random_device{}())
{
}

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

const std::vector<std::vector<Tile>> &World::getTiles() const
{
    return _tiles;
}

std::vector<std::vector<Tile>> &World::getTiles()
{
    return _tiles;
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

void World::initializeResources()
{
    for (auto &row : _tiles) {
        for (Tile &tile : row) {
            for (std::size_t i = 0; i < Resource::COUNT; ++i)
                tile.resources[i] = 0;
        }
    }
    respawnMissingResources();
}

int World::getResourceTarget(std::size_t resource) const
{
    int target = static_cast<int>(_width * _height
        * Resource::DENSITIES[resource]);

    return std::max(1, target);
}

int World::countResource(std::size_t resource) const
{
    int total = 0;

    for (const auto &row : _tiles) {
        for (const Tile &tile : row)
            total += tile.resources[resource];
    }
    return total;
}

std::pair<int, int> World::addRandomResource(std::size_t resource)
{
    std::uniform_int_distribution<int> xDistribution(0, _width - 1);
    std::uniform_int_distribution<int> yDistribution(0, _height - 1);
    int x = xDistribution(_rng);
    int y = yDistribution(_rng);

    ++getTile(x, y).resources[resource];
    return {x, y};
}

std::vector<std::pair<int, int>> World::respawnMissingResources()
{
    std::vector<std::pair<int, int>> changedTiles;

    for (std::size_t resource = 0; resource < Resource::COUNT; ++resource) {
        int missing = getResourceTarget(resource) - countResource(resource);

        for (int amount = 0; amount < missing; ++amount) {
            std::pair<int, int> tile = addRandomResource(resource);

            if (std::find(changedTiles.begin(), changedTiles.end(), tile)
                == changedTiles.end())
                changedTiles.push_back(tile);
        }
    }
    return changedTiles;
}

bool World::takeResource(int x, int y, int resource)
{
    Tile &tile = getTile(x, y);

    if (resource < 0 || resource >= static_cast<int>(Resource::COUNT))
        return false;
    if (tile.resources[static_cast<std::size_t>(resource)] <= 0)
        return false;
    --tile.resources[static_cast<std::size_t>(resource)];
    return true;
}

void World::placeResource(int x, int y, int resource)
{
    Tile &tile = getTile(x, y);

    if (resource < 0 || resource >= static_cast<int>(Resource::COUNT))
        return;
    ++tile.resources[static_cast<std::size_t>(resource)];
}

bool World::hasResources(int x, int y,
    const std::array<int, Resource::COUNT> &resources) const
{
    const Tile &tile = getTile(x, y);

    for (std::size_t i = 0; i < Resource::COUNT; ++i) {
        if (tile.resources[i] < resources[i])
            return false;
    }
    return true;
}

void World::consumeResources(int x, int y,
    const std::array<int, Resource::COUNT> &resources)
{
    Tile &tile = getTile(x, y);

    for (std::size_t i = 0; i < Resource::COUNT; ++i)
        tile.resources[i] -= resources[i];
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
