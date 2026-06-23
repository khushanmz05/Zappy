#pragma once

#include "Client.hpp"
#include "Config.hpp"
#include "World.hpp"

#include <chrono>
#include <random>
#include <utility>
#include <vector>

class ResourceManager {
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
    std::mt19937 _rng;
    std::chrono::steady_clock::time_point _nextRespawn;

    int getTarget(std::size_t resource) const;
    int count(std::size_t resource) const;
    long long getIntervalMilliseconds() const;
    std::pair<int, int> addRandom(std::size_t resource);
    void respawnMissing();
};
