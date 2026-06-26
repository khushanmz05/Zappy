#pragma once

#include "AiClient.hpp"
#include "AiProtocol.hpp"
#include "CoordinationState.hpp"
#include "TeamExpansionStrategy.hpp"

#include <string>

class DemoAi {
public:
    DemoAi(AiClient &client, const Args &args,
        const std::string &executablePath, const std::string &sender,
        int requestId, bool canSpawnTeammates);

    bool run();

private:
    AiClient &_client;
    Args _args;
    std::string _executablePath;
    CoordinationState _coordination;
    TeamExpansionStrategy _expansion;
    int _requestId;
    int _spawnedPlayers = 0;
    bool _canSpawnTeammates = false;

    bool fail(const std::string &message) const;
    bool processCoordination();
    std::string currentTile(const std::string &lookResponse) const;
    bool tileHasResource(const std::string &tile,
        const std::string &resource) const;
    int resourceAmountFromInventory(const std::string &inventoryResponse,
        const std::string &resource) const;
    bool searchResource(const std::string &resource, int maxAttempts);
    bool searchMove(int attempt);
    bool ensureFood();
    bool ensureTeamCapacity();
    bool spawnTeammate();
    bool spawnAvailableTeammates();
    bool waitForTeamExpansion(int activePlayers, int maxAttempts);
    bool prepareLinemate();
    bool coordinateIncantation();
};
