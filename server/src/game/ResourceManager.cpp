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
    std::array<int, 7> targets;

    for (std::size_t resource = 0; resource < targets.size(); ++resource)
        targets[resource] = getTarget(resource);

    _world.fillResources(targets, _rng);
    _nextRespawn = std::chrono::steady_clock::now() + std::chrono::milliseconds(getIntervalMilliseconds());
}

int ResourceManager::getTarget(std::size_t resource) const
{
    static const std::array<double, 7> densities = {
        0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05};
    int target = static_cast<int>(
        _config.width * _config.height * densities[resource]);

    return std::max(1, target);
}

long long ResourceManager::getIntervalMilliseconds() const
{
    return std::max(1LL, 20000LL / _config.freq);
}

void ResourceManager::respawnMissing()
{
    std::array<int, 7> targets;

    for (std::size_t resource = 0; resource < targets.size(); ++resource)
        targets[resource] = getTarget(resource);

    std::vector<std::pair<int, int>> changedTiles =
        _world.respawnResources(targets, _rng);

    for (const auto &tile : changedTiles)
    {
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
