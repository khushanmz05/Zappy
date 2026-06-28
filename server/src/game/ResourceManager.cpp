#include "ResourceManager.hpp"
#include "GuiBroadcaster.hpp"

#include <algorithm>

ResourceManager::ResourceManager(const Config &config, World &world,
    std::vector<Client> &clients)
    : _config(config), _world(world), _clients(clients)
{
    _nextRespawn = std::chrono::steady_clock::now();
}

void ResourceManager::initialize()
{
    _world.initializeResources();
    _nextRespawn = std::chrono::steady_clock::now()
        + std::chrono::milliseconds(getIntervalMilliseconds());
}

long long ResourceManager::getIntervalMilliseconds() const
{
    return std::max(1LL, 20000LL / _config.freq);
}

void ResourceManager::respawnMissing()
{
    std::vector<std::pair<int, int>> changedTiles =
        _world.respawnMissingResources();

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
    _nextRespawn = now + std::chrono::milliseconds(getIntervalMilliseconds());
}

long long ResourceManager::timeUntilUpdate() const
{
    auto remaining = std::chrono::duration_cast<
                         std::chrono::milliseconds>(
                         _nextRespawn - std::chrono::steady_clock::now())
                         .count();

    if (remaining < 0)
        return 0;
    return remaining;
}
