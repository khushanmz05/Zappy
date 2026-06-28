#pragma once

#include "AiClient.hpp"
#include "AiProtocol.hpp"
#include "CoordinationState.hpp"
#include "TeamExpansionStrategy.hpp"

#include <string>
#include <sys/types.h>
#include <vector>

class DemoAi {
public:
    DemoAi(AiClient &client, const Args &args,
        const std::string &executablePath, const std::string &sender,
        int requestId, bool isFollower, bool canSpawnTeammates);

    bool run();

private:
    AiClient &_client;
    Args _args;
    std::string _executablePath;
    CoordinationState _coordination;
    TeamExpansionStrategy _expansion;
    int _requestId;
    int _spawnedPlayers = 0;
    bool _isFollower = false;
    bool _canSpawnTeammates = false;
    std::vector<pid_t> _spawnedPids;

    bool fail(const std::string &message) const;
    bool processCoordination();
    bool hasActiveCurrentLevelRequest() const;
    std::vector<std::string> splitLookTiles(
        const std::string &lookResponse) const;
    std::string currentTile(const std::string &lookResponse) const;
    bool tileHasResource(const std::string &tile,
        const std::string &resource) const;
    int tileResourceCount(const std::string &tile,
        const std::string &resource) const;
    int firstTileWithResource(const std::string &lookResponse,
        const std::string &resource) const;
    int resourceAmountFromInventory(const std::string &inventoryResponse,
        const std::string &resource) const;
    bool searchResource(const std::string &resource, int maxAttempts);
    bool searchAndTakeFood(int minimumFood, int maxAttempts);
    bool takeFoodIfVisible(const std::string &tile);
    bool takeFoodFromTile(const std::string &tile, int targetFood,
        int &food);
    bool moveTowardTile(int tileIndex);
    bool searchMove(int attempt);
    bool ensureFood();
    bool hasEnoughFoodToWait(int minimumFood);
    bool ensureTeamCapacity();
    bool spawnTeammate();
    void reapSpawnedTeammates();
    void cleanupSpawnedTeammates();
    bool spawnAvailableTeammates();
    bool waitForTeamExpansion(int activePlayers, int maxAttempts);
    int estimatedActivePlayers() const;
    bool collectResource(const std::string &resource, int amount);
    bool collectCurrentLevelResources();
    bool setCurrentLevelResources();
    bool prepareCurrentLevelResources();
    bool shouldCoordinateCurrentLevel();
    bool waitAsHelperForCurrentLevel(int level);
    bool coordinateIncantation();
    bool runFollower();
};
