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
    bool startIncantation(Client &client);
    void finishIncantation(Client &client);
    void cancelIncantationsForPlayer(int playerId);

private:
    struct IncantationState {
        int initiatorId;
        int x;
        int y;
        int level;
        std::vector<int> playerIds;
    };

    const Config &_config;
    World &_world;
    std::vector<Client> &_clients;
    std::vector<IncantationState> _incantations;

    std::string inventory(const Client &client) const;
    std::string look(const Client &client) const;
    std::string move(Client &client, CommandType type);
    std::string take(Client &client, const std::string &resource);
    std::string set(Client &client, const std::string &resource);
    std::string broadcast(Client &client, const std::string &message);
    std::string connectNbr(const Client &client) const;
    std::string broadcast(Client &client, const std::string &message);
    int getConnectedPlayers(const std::string &team) const;
    int broadcastDirection(const PlayerState &sender,
        const PlayerState &receiver) const;
    std::vector<Client *> getIncantationPlayers(const PlayerState &player);
    bool hasRequiredResources(const IncantationState &state) const;
    bool participantsAreValid(const IncantationState &state) const;
    Client *findPlayer(int playerId);
    int findIncantation(int initiatorId) const;
    void freezePlayers(const IncantationState &state, bool frozen);
    void sendIncantationFailure(const IncantationState &state);
    void sendIncantationSuccess(const IncantationState &state);
};
