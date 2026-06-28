#pragma once

#include "Client.hpp"
#include "Config.hpp"
#include "World.hpp"

#include <chrono>
#include <vector>

class ResourceManager
{
public:
    ResourceManager(const Config &config, World &world,
                    std::vector<Client> &clients);

    void initialize();
    void update();
    long long timeUntilUpdate() const;

private:
    const Config &_config;
    World &_world;
    std::vector<Client> &_clients;
    std::chrono::steady_clock::time_point _nextRespawn;

    long long getIntervalMilliseconds() const;
    void respawnMissing();
};
