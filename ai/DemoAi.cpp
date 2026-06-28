#include "DemoAi.hpp"
#include "AiLog.hpp"
#include "IncantationRules.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <vector>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

DemoAi::DemoAi(AiClient &client, const Args &args,
    const std::string &executablePath, const std::string &sender,
    int requestId, bool isFollower, bool canSpawnTeammates)
    : _client(client), _coordination(client, args.name, sender),
    _expansion(client)
{
    _args = args;
    _executablePath = executablePath;
    _requestId = requestId;
    _isFollower = isFollower;
    _canSpawnTeammates = canSpawnTeammates;
}

bool DemoAi::fail(const std::string &message) const
{
    if (!_client.isAlive())
        aiDebugLog() << "Objective failed: AI is dead" << std::endl;
    else
        aiDebugLog() << "Objective failed: " << message << std::endl;
    return false;
}

bool DemoAi::processCoordination()
{
    _coordination.processPendingBroadcasts();
    return _client.isAlive();
}

bool DemoAi::hasActiveCurrentLevelRequest() const
{
    return _coordination.activeRequestId() != 0
        && _coordination.activeRequestLevel() == _client.currentLevel();
}

std::vector<std::string> DemoAi::splitLookTiles(
    const std::string &lookResponse) const
{
    std::vector<std::string> tiles;
    std::size_t begin = lookResponse.find('[');
    std::size_t end = lookResponse.rfind(']');
    std::string content;
    std::string tile;
    std::istringstream stream;

    if (begin == std::string::npos || end == std::string::npos || end <= begin)
        return tiles;
    content = lookResponse.substr(begin + 1, end - begin - 1);
    stream.str(content);
    while (std::getline(stream, tile, ',')) {
        while (!tile.empty() && tile.front() == ' ')
            tile.erase(tile.begin());
        while (!tile.empty() && tile.back() == ' ')
            tile.pop_back();
        tiles.push_back(tile);
    }
    if (tiles.empty())
        tiles.push_back(content);
    return tiles;
}

std::string DemoAi::currentTile(const std::string &lookResponse) const
{
    std::vector<std::string> tiles = splitLookTiles(lookResponse);

    if (tiles.empty())
        return "";
    return tiles.front();
}

bool DemoAi::tileHasResource(const std::string &tile,
    const std::string &resource) const
{
    return tileResourceCount(tile, resource) > 0;
}

int DemoAi::tileResourceCount(const std::string &tile,
    const std::string &resource) const
{
    std::istringstream stream(tile);
    std::string item;
    int count = 0;

    while (stream >> item) {
        if (item == resource)
            count++;
    }
    return count;
}

int DemoAi::firstTileWithResource(const std::string &lookResponse,
    const std::string &resource) const
{
    std::vector<std::string> tiles = splitLookTiles(lookResponse);

    for (std::size_t index = 0; index < tiles.size(); index++) {
        if (tileHasResource(tiles[index], resource))
            return static_cast<int>(index);
    }
    return -1;
}

int DemoAi::resourceAmountFromInventory(const std::string &response,
    const std::string &resource) const
{
    std::string cleaned = response;
    std::istringstream stream;
    std::string item;
    int amount = 0;

    for (char &character : cleaned) {
        if (character == '[' || character == ']' || character == ',')
            character = ' ';
    }
    stream.str(cleaned);
    while (stream >> item >> amount) {
        if (item == resource)
            return amount < 0 ? 0 : amount;
    }
    return 0;
}

bool DemoAi::searchMove(int attempt)
{
    int width = _client.mapWidth();

    if (width < 2)
        width = 2;
    if (attempt % width == 0)
        return _client.right() && _client.forward() && _client.left();
    return _client.forward();
}

bool DemoAi::takeFoodIfVisible(const std::string &tile)
{
    int availableFood = tileResourceCount(tile, "food");

    while (availableFood > 0) {
        aiDebugLog() << "Objective: Taking visible food for safety" << std::endl;
        if (!_client.take("food"))
            return _client.isAlive();
        availableFood--;
    }
    return _client.isAlive();
}

bool DemoAi::takeFoodFromTile(const std::string &tile, int targetFood, int &food)
{
    int availableFood = tileResourceCount(tile, "food");

    while (availableFood > 0 && food < targetFood) {
        aiDebugLog() << "Objective: Taking visible food for safety" << std::endl;
        if (!_client.take("food"))
            return _client.isAlive();
        food++;
        aiDebugLog() << "Food: " << food << std::endl;
        availableFood--;
    }
    return _client.isAlive();
}

bool DemoAi::moveTowardTile(int tileIndex)
{
    int distance = 0;
    int rowStart = 0;
    int offset = 0;
    int lateral = 0;

    if (tileIndex <= 0)
        return true;
    while ((distance + 1) * (distance + 1) <= tileIndex)
        distance++;
    rowStart = distance * distance;
    offset = tileIndex - rowStart;
    lateral = offset - distance;
    if (lateral < 0) {
        if (!_client.right())
            return false;
        for (int step = 0; step < -lateral; step++) {
            if (!_client.forward())
                return false;
        }
        if (!_client.left())
            return false;
    }
    if (lateral > 0) {
        if (!_client.left())
            return false;
        for (int step = 0; step < lateral; step++) {
            if (!_client.forward())
                return false;
        }
        if (!_client.right())
            return false;
    }
    for (int step = 0; step < distance; step++) {
        if (!_client.forward())
            return false;
    }
    return true;
}
bool DemoAi::searchAndTakeFood(int minimumFood, int maxAttempts)
{
    int startLevel = _client.currentLevel();
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");
    int acceptableFood = minimumFood;

    if (food >= acceptableFood)
        return true;
    for (int attempt = 1; attempt <= maxAttempts && food < acceptableFood;
        attempt++) {
        std::string look = _client.look();
        std::string tile = currentTile(look);
        int foodTile = firstTileWithResource(look, "food");

        aiDebugLog() << "Objective: Searching food (attempt " << attempt
            << "/" << maxAttempts << ")" << std::endl;
        aiDebugLog() << "Look: " << look << std::endl;
        if (!_client.isAlive() || _client.currentLevel() != startLevel)
            return _client.isAlive();
        if (processCoordination()) {
            if (!_client.isAlive() || _client.currentLevel() != startLevel)
                return _client.isAlive();
            if (hasActiveCurrentLevelRequest() && food >= 10)
                return true;
            if (food >= acceptableFood)
                return true;
        }
        if (attempt % 8 == 0) {
            inventory = _client.inventory();
            food = resourceAmountFromInventory(inventory, "food");
            aiDebugLog() << "Inventory: " << inventory << std::endl;
            aiDebugLog() << "Food: " << food << std::endl;
        }
        if (foodTile == 0) {
            if (!takeFoodFromTile(tile, acceptableFood, food))
                return false;
            continue;
        }
        if (foodTile > 0) {
            if (!moveTowardTile(foodTile))
                return false;
            continue;
        }
        if (!searchMove(attempt))
            return false;
    }
    if (food >= acceptableFood)
        return true;
    aiDebugLog() << "Objective: food search ended below safe buffer, "
        << "continuing replanning" << std::endl;
    return _client.isAlive() && food > 0;
}

bool DemoAi::searchResource(const std::string &resource, int maxAttempts)
{
    int startLevel = _client.currentLevel();

    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        std::string look = _client.look();
        std::string tile = currentTile(look);

        aiDebugLog() << "Objective: Searching " << resource << " (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        aiDebugLog() << "Look: " << look << std::endl;
        if (!_client.isAlive() || _client.currentLevel() != startLevel)
            return _client.isAlive();
        if (resource != "food" && !takeFoodIfVisible(tile))
            return false;
        if (tileHasResource(tile, resource))
            return true;
        if (resource != "food") {
            int resourceTile = firstTileWithResource(look, resource);

            if (attempt % 6 == 0
                && AiClient::foodAmountFromInventory(_client.inventory()) < 10) {
                if (!searchAndTakeFood(16, maxAttempts))
                    return false;
                if (hasActiveCurrentLevelRequest())
                    return true;
                continue;
            }
            if (resourceTile > 0) {
                if (!moveTowardTile(resourceTile))
                    return false;
                continue;
            }
        }
        if (_coordination.processPendingBroadcasts()) {
            if (!_client.isAlive() || _client.currentLevel() != startLevel)
                return _client.isAlive();
            if (hasActiveCurrentLevelRequest())
                return true;
        }
        if (!searchMove(attempt))
            return false;
    }
    return false;
}

bool DemoAi::ensureFood()
{
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");
    const int minimumFood = 20;
    int attempts = _client.mapWidth() * _client.mapHeight();

    aiDebugLog() << "Inventory: " << inventory << std::endl;
    aiDebugLog() << "Food: " << food << std::endl;
    if (!processCoordination())
        return false;
    if (food >= minimumFood)
        return true;
    if (!searchAndTakeFood(minimumFood, attempts)) {
        if (!_client.isAlive())
            return false;
        aiDebugLog() << "Objective: food not found yet, replanning"
            << std::endl;
        return true;
    }
    if (!processCoordination())
        return false;
    return true;
}

bool DemoAi::hasEnoughFoodToWait(int minimumFood)
{
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");

    aiDebugLog() << "Inventory: " << inventory << std::endl;
    aiDebugLog() << "Food: " << food << std::endl;
    if (food < minimumFood) {
        aiDebugLog() << "Coordination: food too low to wait without moving"
            << std::endl;
        return false;
    }
    return true;
}

bool DemoAi::ensureTeamCapacity()
{
    reapSpawnedTeammates();
    int activePlayers = estimatedActivePlayers();

    _coordination.setObjective("checking_team_capacity");
    aiDebugLog() << "Objective: Checking team capacity" << std::endl;
    if (!_expansion.refreshCapacity(activePlayers))
        return false;
    aiDebugLog() << "Expansion: active " << _expansion.activePlayers()
        << ", required " << _expansion.requiredPlayers()
        << ", slots " << _expansion.availableSlots()
        << ", pending eggs " << _expansion.pendingEggs() << std::endl;
    if (_expansion.activePlayers() >= _expansion.requiredPlayers())
        return true;
    if (!_canSpawnTeammates) {
        aiDebugLog() << "Expansion: teammate process does not create new AI" << std::endl;
        return true;
    }
    if (!spawnAvailableTeammates())
        return false;
    if (!_expansion.needsAdditionalSlots())
        return true;
    if (!_expansion.createEggIfNeeded())
        return false;
    return waitForTeamExpansion(activePlayers, 20);
}

bool DemoAi::spawnTeammate()
{
    std::string port = std::to_string(_args.port);
    pid_t pid = fork();

    if (pid < 0) {
        aiDebugLog() << "Expansion: failed to start teammate" << std::endl;
        return false;
    }
    if (pid == 0) {
        setenv("ZAPPY_AI_TEAMMATE", "1", 1);
        execl(_executablePath.c_str(), _executablePath.c_str(),
            "-p", port.c_str(), "-n", _args.name.c_str(),
            "-h", _args.host.c_str(), nullptr);
        aiDebugLog() << "Expansion: failed to launch teammate" << std::endl;
        std::_Exit(84);
    }
    _spawnedPlayers++;
    _spawnedPids.push_back(pid);
    aiDebugLog() << "Expansion: started teammate process " << pid << std::endl;
    return true;
}

void DemoAi::reapSpawnedTeammates()
{
    for (std::size_t index = 0; index < _spawnedPids.size();) {
        pid_t pid = _spawnedPids[index];
        int status = 0;
        pid_t result = waitpid(pid, &status, WNOHANG);

        if (result == pid) {
            aiDebugLog() << "Expansion: teammate process " << pid
                << " exited" << std::endl;
            _spawnedPids.erase(_spawnedPids.begin()
                + static_cast<long>(index));
            if (_spawnedPlayers > 0)
                _spawnedPlayers--;
            continue;
        }
        index++;
    }
}

void DemoAi::cleanupSpawnedTeammates()
{
    reapSpawnedTeammates();
    for (pid_t pid : _spawnedPids) {
        if (pid <= 0)
            continue;
        if (waitpid(pid, nullptr, WNOHANG) == 0)
            kill(pid, SIGTERM);
    }
    for (pid_t pid : _spawnedPids) {
        if (pid > 0)
            waitpid(pid, nullptr, 0);
    }
    _spawnedPids.clear();
}

bool DemoAi::spawnAvailableTeammates()
{
    reapSpawnedTeammates();
    int missingPlayers = _expansion.missingPlayers();
    int availableSlots = _expansion.availableSlots();

    if (missingPlayers <= 0)
        return true;
    while (missingPlayers > 0 && availableSlots > 0) {
        if (!spawnTeammate())
            return false;
        missingPlayers--;
        availableSlots--;
    }
    return true;
}

bool DemoAi::waitForTeamExpansion(int activePlayers, int maxAttempts)
{
    _coordination.setObjective("expanding_team");
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        activePlayers = estimatedActivePlayers();
        aiDebugLog() << "Expansion: checking team capacity (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        if (!_expansion.refreshCapacity(activePlayers))
            return false;
        aiDebugLog() << "Expansion: active " << _expansion.activePlayers()
            << ", required " << _expansion.requiredPlayers()
            << ", slots " << _expansion.availableSlots()
            << ", pending eggs " << _expansion.pendingEggs()
            << std::endl;
        if (!spawnAvailableTeammates())
            return false;
        if (!_expansion.needsAdditionalSlots())
            return true;
        if (_expansion.pendingEggs() == 0 && !_expansion.createEggIfNeeded())
            return false;
        if (!_coordination.maintainFood(5))
            return fail("food management failed during expansion");
        if (!processCoordination())
            return false;
    }
    return fail("team expansion timed out");
}

int DemoAi::estimatedActivePlayers() const
{
    int activePlayers = _coordination.knownPlayerCount();
    int arrivedPlayers = _coordination.arrivedParticipantCount();
    int spawnedPlayers = _spawnedPlayers + 1;

    if (_canSpawnTeammates)
        return spawnedPlayers < 1 ? 1 : spawnedPlayers;
    if (activePlayers < arrivedPlayers)
        activePlayers = arrivedPlayers;
    if (activePlayers < spawnedPlayers)
        activePlayers = spawnedPlayers;
    if (activePlayers < 1)
        activePlayers = 1;
    return activePlayers;
}

bool DemoAi::collectResource(const std::string &resource, int amount)
{
    std::string inventory;
    int currentAmount = 0;
    int attempts = _client.mapWidth() * _client.mapHeight() * 2;
    int startLevel = _client.currentLevel();

    inventory = _client.inventory();
    currentAmount = resourceAmountFromInventory(inventory, resource);
    while (currentAmount < amount) {
        int food = resourceAmountFromInventory(inventory, "food");

        if (resource != "food" && food < 5) {
            aiDebugLog() << "Objective: Food buffer low during resource search"
                << std::endl;
            if (!ensureFood())
                return false;
            inventory = _client.inventory();
            currentAmount = resourceAmountFromInventory(inventory, resource);
            continue;
        }
        aiDebugLog() << "Objective: Collecting " << resource << " ("
            << currentAmount << "/" << amount << ")" << std::endl;
        if (!searchResource(resource, attempts))
            return fail(resource + " not found");
        if (!_client.isAlive() || _client.currentLevel() != startLevel)
            return _client.isAlive();
        if (hasActiveCurrentLevelRequest())
            return true;
        if (!_client.take(resource)) {
            aiDebugLog() << "Objective: Take " << resource
                << " failed, continuing search" << std::endl;
            continue;
        }
        inventory = _client.inventory();
        currentAmount = resourceAmountFromInventory(inventory, resource);
        aiDebugLog() << "Inventory: " << inventory << std::endl;
        if (!processCoordination())
            return false;
    }
    return true;
}

bool DemoAi::collectCurrentLevelResources()
{
    for (const std::string &resource : resourceNames()) {
        int required = requiredResourceAmountForLevel(_client.currentLevel(),
            resource);

        if (resource == "food" || required <= 0)
            continue;
        if (!collectResource(resource, required))
            return false;
        if (_coordination.activeRequestId() != 0
            && _coordination.activeRequestLevel() == _client.currentLevel())
            return true;
    }
    return ensureFood();
}

bool DemoAi::setCurrentLevelResources()
{
    int startLevel = _client.currentLevel();
    std::string inventory = _client.inventory();
    std::string look = _client.look();
    std::string tile = currentTile(look);

    aiDebugLog() << "Inventory: " << inventory << std::endl;
    aiDebugLog() << "Look: " << look << std::endl;
    for (const std::string &resource : resourceNames()) {
        int required = requiredResourceAmountForLevel(startLevel, resource);
        int missingOnTile = required - tileResourceCount(tile, resource);

        if (resource == "food" || required <= 0 || missingOnTile <= 0)
            continue;
        if (resourceAmountFromInventory(inventory, resource) < missingOnTile) {
            aiDebugLog() << "Objective: missing " << resource
                << " before setting resources" << std::endl;
            return false;
        }
    }
    for (const std::string &resource : resourceNames()) {
        int required = requiredResourceAmountForLevel(startLevel, resource);
        int missingOnTile = required - tileResourceCount(tile, resource);

        if (resource == "food" || required <= 0 || missingOnTile <= 0)
            continue;
        for (int count = 0; count < missingOnTile; count++) {
            aiDebugLog() << "Objective: Setting " << resource << std::endl;
            if (!_client.set(resource)) {
                aiDebugLog() << "Objective: Set " << resource
                    << " failed, aborting incantation" << std::endl;
                return false;
            }
            if (_client.currentLevel() != startLevel)
                return false;
        }
    }
    return processCoordination();
}

bool DemoAi::prepareCurrentLevelResources()
{
    if (!collectCurrentLevelResources())
        return false;
    return setCurrentLevelResources();
}

bool DemoAi::shouldCoordinateCurrentLevel()
{
    const int electionAttempts = 12;

    if (requiredPlayerCountForLevel(_client.currentLevel()) <= 1)
        return true;
    if (_coordination.activeRequestId() != 0
        && _coordination.activeRequestLevel() == _client.currentLevel())
        return false;
    _coordination.setObjective("electing_coordinator");
    for (int attempt = 1; attempt <= electionAttempts; attempt++) {
        if (!_coordination.broadcastStatus())
            return true;
        if (!processCoordination())
            return false;
        if (_coordination.activeRequestId() != 0
            && _coordination.activeRequestLevel() == _client.currentLevel())
            return false;
        usleep(20000);
    }
    if (_coordination.activeRequestId() != 0
        && _coordination.activeRequestLevel() == _client.currentLevel())
        return false;
    if (_coordination.hasLowerSameLevelTeammate()) {
        aiDebugLog() << "Coordination: lower same-level teammate found, "
            << "waiting as helper" << std::endl;
        return false;
    }
    aiDebugLog() << "Coordination: taking coordinator role for level "
        << _client.currentLevel() << std::endl;
    return true;
}

bool DemoAi::waitAsHelperForCurrentLevel(int level)
{
    const int maxAttempts = 180;

    _coordination.setObjective("waiting_for_coordinator");
    for (int attempt = 1; attempt <= maxAttempts && _client.isAlive();
        attempt++) {
        if (_client.currentLevel() > level) {
            _coordination.resetIncantation();
            return true;
        }
        if (_coordination.objective() != "waiting_for_incantation"
            && attempt % 5 == 1 && !_coordination.broadcastStatus())
            return false;
        if (!processCoordination())
            return false;
        if (_client.currentLevel() > level) {
            _coordination.resetIncantation();
            return true;
        }
        if (_coordination.objective() == "waiting_for_incantation") {
            if (attempt % 20 == 0 && !hasEnoughFoodToWait(4)) {
                aiDebugLog() << "Coordination: low food after arrival, "
                    << "replanning" << std::endl;
                _coordination.resetIncantation();
                return true;
            }
            if (attempt % 80 == 0) {
                aiDebugLog() << "Coordination: stale arrived request, "
                    << "replanning" << std::endl;
                _coordination.resetIncantation();
                return true;
            }
        } else if (_coordination.activeRequestId() == 0) {
            if (attempt % 3 == 0 && !hasEnoughFoodToWait(8)) {
                _coordination.resetIncantation();
                return true;
            }
        } else {
            if (attempt % 5 == 0 && !hasEnoughFoodToWait(6)) {
                aiDebugLog() << "Coordination: low food while joining, "
                    << "replanning" << std::endl;
                _coordination.resetIncantation();
                return true;
            }
            if (attempt % 80 == 0) {
                aiDebugLog() << "Coordination: stale join request, "
                    << "replanning" << std::endl;
                _coordination.resetIncantation();
                return true;
            }
        }
        if (attempt % 60 == 0 && _coordination.activeRequestId() == 0
            && !_coordination.hasLowerSameLevelTeammate()) {
            aiDebugLog() << "Coordination: no lower same-level coordinator "
                << "known anymore" << std::endl;
            return true;
        }
        usleep(20000);
    }
    _coordination.resetIncantation();
    return _client.isAlive();
}

bool DemoAi::coordinateIncantation()
{
    const int maxWaitAttempts = 180;
    int startingLevel = _client.currentLevel();

    if (_expansion.requiredPlayers() <= 1) {
        aiDebugLog() << "Coordination: one player required, starting incantation"
            << std::endl;
        return _client.incantation();
    }
    _coordination.setObjective("requesting_incantation");
    if (!_coordination.broadcastStatus())
        return fail("could not broadcast status");
    if (!_coordination.requestIncantation(_requestId))
        return fail("could not request incantation");
    for (int attempt = 1; attempt <= maxWaitAttempts; attempt++) {
        if (_client.currentLevel() > startingLevel)
            return true;
        if (_coordination.participantsReady())
            return true;
        if (_coordination.activeRequestId() == 0)
            return false;
        if (_coordination.activeRequestId() != _requestId) {
            aiDebugLog() << "Coordination: yielded to another request"
                << std::endl;
            return waitAsHelperForCurrentLevel(startingLevel);
        }
        aiDebugLog() << "Coordination: waiting for team (attempt "
            << attempt << "/" << maxWaitAttempts << ")" << std::endl;
        if (attempt % 8 == 0 && !hasEnoughFoodToWait(6)) {
            aiDebugLog() << "Coordination: coordinator food buffer low, "
                << "replanning" << std::endl;
            _coordination.resetIncantation();
            return false;
        }
        if (!_coordination.repeatIncantationRequest())
            return fail("could not repeat incantation request");
        if (!processCoordination())
            return false;
        usleep(20000);
    }
    return fail("not enough participants for incantation");
}

bool DemoAi::runFollower()
{
    aiDebugLog() << "Objective: Starting follower AI" << std::endl;
    while (_client.currentLevel() < 2) {
        aiDebugLog() << "Objective: Follower preparing level 2" << std::endl;
        if (!prepareCurrentLevelResources())
            return false;
        if (_client.currentLevel() >= 2)
            break;
        if (!coordinateIncantation())
            return false;
    }
    aiDebugLog() << "Objective: Follower switching to active AI" << std::endl;
    _coordination.resetIncantation();
    _isFollower = false;
    _canSpawnTeammates = false;
    return run();
}

bool DemoAi::run()
{
    try {
        if (_isFollower)
            return runFollower();
        aiDebugLog() << "Objective: Starting continuous level demo"
            << std::endl;
        while (_client.isAlive()) {
            if (_client.currentLevel() > maxIncantationLevel()) {
                aiDebugLog() << "Objective: Maximum level reached, surviving"
                    << std::endl;
                if (!ensureFood() || !processCoordination())
                    break;
                continue;
            }
            aiDebugLog() << "Objective: Preparing level "
                << _client.currentLevel() + 1 << std::endl;
            int planningLevel = _client.currentLevel();

            if (!ensureTeamCapacity()) {
                if (!_client.isAlive())
                    break;
                return false;
            }
            if (!collectCurrentLevelResources()) {
                if (!_client.isAlive())
                    break;
                return false;
            }
            if (_client.currentLevel() != planningLevel) {
                _coordination.resetIncantation();
                continue;
            }
            if (!shouldCoordinateCurrentLevel()
                || (_coordination.activeRequestId() != 0
                && _coordination.activeRequestLevel() == _client.currentLevel())) {
                int helperLevel = _client.currentLevel();

                if (!waitAsHelperForCurrentLevel(helperLevel)) {
                    if (!_client.isAlive())
                        break;
                    return false;
                }
                continue;
            }
            if (_client.currentLevel() != planningLevel) {
                _coordination.resetIncantation();
                continue;
            }
            if (!hasEnoughFoodToWait(8))
                continue;
            if (!setCurrentLevelResources()) {
                if (!_client.isAlive())
                    break;
                _coordination.resetIncantation();
                aiDebugLog() << "Objective: resource setup failed, replanning"
                    << std::endl;
                continue;
            }
            if (requiredPlayerCountForLevel(_client.currentLevel()) > 1) {
                aiDebugLog() << "Objective: Gathering participants" << std::endl;
                if (!coordinateIncantation()) {
                    if (!_client.isAlive())
                        break;
                    _coordination.resetIncantation();
                    continue;
                }
                if (_client.currentLevel() != planningLevel) {
                    _coordination.resetIncantation();
                    continue;
                }
            }
            aiDebugLog() << "Objective: Starting incantation" << std::endl;
            if (!_client.incantation()) {
                if (!_client.isAlive())
                    break;
                _coordination.resetIncantation();
                aiDebugLog() << "Objective: incantation rejected, replanning"
                    << std::endl;
                continue;
            }
            _coordination.resetIncantation();
        }
        aiDebugLog() << "Objective: AI stopped at level "
            << _client.currentLevel() << std::endl;
        cleanupSpawnedTeammates();
        return true;
    } catch (const std::exception &error) {
        cleanupSpawnedTeammates();
        return fail(error.what());
    }
}
