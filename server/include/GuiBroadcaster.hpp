#pragma once

#include "Client.hpp"
#include "World.hpp"

#include <string>
#include <vector>

class GuiBroadcaster {
public:
    static void send(std::vector<Client> &clients,
        const std::string &message);
    static std::string makeBct(const World &world, int x, int y);
    static std::vector<PlayerState> getPlayers(
        const std::vector<Client> &clients);
};
