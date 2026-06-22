#pragma once

#include "Client.hpp"
#include "Command.hpp"
#include "Config.hpp"
#include "World.hpp"

#include <string>
#include <vector>

class AiCommandExecutor {
public:
    AiCommandExecutor(const Config &config, World &world,
        std::vector<Client> &clients);

    void execute(Client &client, const Command &command);

private:
    const Config &_config;
    World &_world;
    std::vector<Client> &_clients;

    std::string inventory(const Client &client) const;
    std::string look(const Client &client) const;
    std::string move(Client &client, CommandType type);
    std::string take(Client &client, const std::string &resource);
    std::string set(Client &client, const std::string &resource);
    std::string connectNbr(const Client &client) const;
    int getConnectedPlayers(const std::string &team) const;
};
