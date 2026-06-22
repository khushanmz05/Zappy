#pragma once

#include "Client.hpp"
#include "Config.hpp"

#include <vector>

class FoodManager {
public:
    FoodManager(const Config &config, std::vector<Client> &clients);

    void start(Client &client) const;
    void update();
    long long timeUntilUpdate() const;

private:
    const Config &_config;
    std::vector<Client> &_clients;

    long long tickMilliseconds() const;
    void consumeFood(Client &client);
    void killPlayer(Client &client);
};
