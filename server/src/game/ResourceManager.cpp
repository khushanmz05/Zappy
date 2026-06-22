#include "ResourceManager.hpp"
#include "GuiBroadcaster.hpp"

#include <algorithm>
#include <array>

ResourceManager::ResourceManager(const Config &config, World &world,
    std::vector<Client> &clients)
    : _config(config), _world(world), _clients(clients),
    _rng(std::random_device{}())
{
    _nextRespawn = std::chrono::steady_clock::now();
}

void ResourceManager::initialize()
{
    for (int y = 0; y < _world.getHeight(); ++y) {
        for (int x = 0; x < _world.getWidth(); ++x) {
            for (std::size_t resource = 0; resource < 7; ++resource)
                _world.getTile(x, y).resources[resource] = 0;
        }
    }
    for (std::size_t resource = 0; resource < 7; ++resource) {
        for (int amount = 0; amount < getTarget(resource); ++amount)
            addRandom(resource);
    }
    _nextRespawn = std::chrono::steady_clock::now()
        + std::chrono::milliseconds(getIntervalMilliseconds());
}

int ResourceManager::getTarget(std::size_t resource) const
{
    static const std::array<double, 7> densities = {
        0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05
    };
    int target = static_cast<int>(
        _config.width * _config.height * densities[resource]);

    return std::max(1, target);
}

int ResourceManager::count(std::size_t resource) const
{
    int total = 0;

    for (int y = 0; y < _world.getHeight(); ++y) {
        for (int x = 0; x < _world.getWidth(); ++x)
            total += _world.getTile(x, y).resources[resource];
    }
    return total;
}

std::pair<int, int> ResourceManager::addRandom(std::size_t resource)
{
    std::uniform_int_distribution<int> xDistribution(
        0, _world.getWidth() - 1);
    std::uniform_int_distribution<int> yDistribution(
        0, _world.getHeight() - 1);
    int x = xDistribution(_rng);
    int y = yDistribution(_rng);

    ++_world.getTile(x, y).resources[resource];
    return {x, y};
}

long long ResourceManager::getIntervalMilliseconds() const
{
    return std::max(1LL, 20000LL / _config.freq);
}

void ResourceManager::respawnMissing()
{
    std::vector<std::pair<int, int>> changedTiles;

    for (std::size_t resource = 0; resource < 7; ++resource) {
        int missing = getTarget(resource) - count(resource);

        for (int amount = 0; amount < missing; ++amount) {
            std::pair<int, int> tile = addRandom(resource);

            if (std::find(changedTiles.begin(), changedTiles.end(), tile)
                == changedTiles.end())
                changedTiles.push_back(tile);
        }
    }
    for (const auto &tile : changedTiles) {
        GuiBroadcaster::send(_clients,
            GuiBroadcaster::makeBct(_world, tile.first, tile.second));
    }
}

void ResourceManager::update()
{
    auto now = std::chrono::steady_clock::now();

    if (now < _nextRespawn)
        return;
    respawnMissing();
    _nextRespawn = now
        + std::chrono::milliseconds(getIntervalMilliseconds());
}

long long ResourceManager::timeUntilUpdate() const
{
    auto remaining = std::chrono::duration_cast<
        std::chrono::milliseconds>(
        _nextRespawn - std::chrono::steady_clock::now()).count();

    if (remaining < 0)
        return 0;
    return remaining;
}
