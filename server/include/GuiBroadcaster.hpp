#pragma once

#include "Client.hpp"
#include "World.hpp"

#include <string>
#include <vector>

class GuiBroadcaster {
public:
    static void send(std::vector<Client> &clients, const std::string &message);
    static std::string makeBct(const World &world, int x, int y);
    static std::string makePnw(const PlayerState &player);
    static std::string makePpo(const PlayerState &player);
    static std::string makePin(const PlayerState &player);
    static std::string makePgt(const PlayerState &player, int resource);
    static std::string makePdr(const PlayerState &player, int resource);
    static std::string makePbc(const PlayerState &player, const std::string &message);
    static std::string makePic(int x, int y, int level, const std::vector<int> &playerIds);
    static std::string makePie(int x, int y, bool success);
    static std::string makePlv(const PlayerState &player);
    static std::vector<PlayerState> getPlayers(const std::vector<Client> &clients);
};
