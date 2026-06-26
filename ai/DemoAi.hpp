#pragma once

#include "AiClient.hpp"
#include "CoordinationState.hpp"
#include "TeamExpansionStrategy.hpp"

#include <string>

class DemoAi {
public:
    DemoAi(AiClient &client, const std::string &team,
        const std::string &sender, int requestId);

    bool run();

private:
    AiClient &_client;
    CoordinationState _coordination;
    TeamExpansionStrategy _expansion;
    int _requestId;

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
    bool waitForTeamExpansion(int activePlayers, int maxAttempts);
    bool prepareLinemate();
    bool coordinateIncantation();
};
