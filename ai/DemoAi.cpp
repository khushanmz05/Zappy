#include "DemoAi.hpp"
#include "IncantationRules.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <signal.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

DemoAi::DemoAi(AiClient &client, const Args &args,
    const std::string &executablePath, const std::string &sender,
    int requestId, bool canSpawnTeammates)
    : _client(client), _coordination(client, args.name, sender),
    _expansion(client)
{
    _args = args;
    _executablePath = executablePath;
    _requestId = requestId;
    _canSpawnTeammates = canSpawnTeammates;
}

bool DemoAi::fail(const std::string &message) const
{
    if (!_client.isAlive())
        std::cout << "Objective failed: AI is dead" << std::endl;
    else
        std::cout << "Objective failed: " << message << std::endl;
    return false;
}

bool DemoAi::processCoordination()
{
    _coordination.processPendingBroadcasts();
    return _client.isAlive();
}

std::string DemoAi::currentTile(const std::string &lookResponse) const
{
    std::size_t begin = lookResponse.find('[');
    std::size_t end = lookResponse.find(',', begin);

    if (begin == std::string::npos)
        return "";
    begin++;
    if (end == std::string::npos)
        end = lookResponse.find(']', begin);
    if (end == std::string::npos)
        return "";
    return lookResponse.substr(begin, end - begin);
}

bool DemoAi::tileHasResource(const std::string &tile,
    const std::string &resource) const
{
    std::istringstream stream(tile);
    std::string item;

    while (stream >> item) {
        if (item == resource)
            return true;
    }
    return false;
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

bool DemoAi::searchResource(const std::string &resource, int maxAttempts)
{
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        std::string look = _client.look();
        std::string tile = currentTile(look);

        std::cout << "Objective: Searching " << resource << " (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        std::cout << "Look: " << look << std::endl;
        if (!_client.isAlive())
            return false;
        if (_coordination.processPendingBroadcasts()) {
            if (!_client.isAlive())
                return false;
            continue;
        }
        if (!_client.isAlive())
            return false;
        if (tileHasResource(tile, resource))
            return true;
        if (!searchMove(attempt))
            return false;
    }
    return false;
}

bool DemoAi::ensureFood()
{
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");
    const int minimumFood = 50;
    int attempts = _client.mapWidth() * _client.mapHeight() * 2;

    std::cout << "Inventory: " << inventory << std::endl;
    std::cout << "Food: " << food << std::endl;
    if (!processCoordination())
        return false;
    while (food < minimumFood) {
        if (!searchResource("food", attempts))
            return fail("food not found");
        if (!_client.take("food")) {
            std::cout << "Objective: Take food failed, continuing search"
                << std::endl;
            continue;
        }
        inventory = _client.inventory();
        food = resourceAmountFromInventory(inventory, "food");
        std::cout << "Inventory: " << inventory << std::endl;
        std::cout << "Food: " << food << std::endl;
        if (!processCoordination())
            return false;
    }
    return true;
}

bool DemoAi::hasEnoughFoodToWait(int minimumFood)
{
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");

    std::cout << "Inventory: " << inventory << std::endl;
    std::cout << "Food: " << food << std::endl;
    if (food < minimumFood) {
        std::cout << "Coordination: food too low to wait without moving"
            << std::endl;
        return false;
    }
    return true;
}

bool DemoAi::ensureTeamCapacity()
{
    int activePlayers = estimatedActivePlayers();

    _coordination.setObjective("checking_team_capacity");
    std::cout << "Objective: Checking team capacity" << std::endl;
    if (!_expansion.refreshCapacity(activePlayers))
        return false;
    std::cout << "Expansion: active " << _expansion.activePlayers()
        << ", required " << _expansion.requiredPlayers()
        << ", slots " << _expansion.availableSlots()
        << ", pending eggs " << _expansion.pendingEggs() << std::endl;
    if (!_canSpawnTeammates) {
        std::cout << "Expansion: teammate process does not create new AI" << std::endl;
        return true;
    }
    if (_client.currentLevel() <= maxIncantationLevel()
        && _spawnedPlayers == 0
        && _expansion.availableSlots() > 0) {
        if (!spawnTeammate())
            return false;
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
        std::cout << "Expansion: failed to start teammate" << std::endl;
        return false;
    }
    if (pid == 0) {
        setenv("ZAPPY_AI_TEAMMATE", "1", 1);
        execl(_executablePath.c_str(), _executablePath.c_str(),
            "-p", port.c_str(), "-n", _args.name.c_str(),
            "-h", _args.host.c_str(), nullptr);
        std::cerr << "Expansion: failed to launch teammate" << std::endl;
        std::_Exit(84);
    }
    _spawnedPlayers++;
    _spawnedPids.push_back(pid);
    std::cout << "Expansion: started teammate process " << pid << std::endl;
    return true;
}

void DemoAi::cleanupSpawnedTeammates()
{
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
    int missingPlayers = _expansion.missingPlayers() - _spawnedPlayers;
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
        std::cout << "Expansion: checking team capacity (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        if (!_expansion.refreshCapacity(activePlayers))
            return false;
        std::cout << "Expansion: active " << _expansion.activePlayers()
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

    inventory = _client.inventory();
    currentAmount = resourceAmountFromInventory(inventory, resource);
    while (currentAmount < amount) {
        std::cout << "Objective: Collecting " << resource << " ("
            << currentAmount << "/" << amount << ")" << std::endl;
        if (!searchResource(resource, attempts))
            return fail(resource + " not found");
        if (!_client.take(resource)) {
            std::cout << "Objective: Take " << resource
                << " failed, continuing search" << std::endl;
            continue;
        }
        inventory = _client.inventory();
        currentAmount = resourceAmountFromInventory(inventory, resource);
        std::cout << "Inventory: " << inventory << std::endl;
        if (!processCoordination())
            return false;
    }
    return true;
}

bool DemoAi::prepareCurrentLevelResources()
{
    for (const std::string &resource : resourceNames()) {
        int required = requiredResourceAmountForLevel(_client.currentLevel(), resource);

        if (resource == "food" || required <= 0)
            continue;
        if (!collectResource(resource, required))
            return false;
    }
    if (!(_canSpawnTeammates && _client.currentLevel() == 3)) {
        if (!ensureFood())
            return false;
    }
    for (const std::string &resource : resourceNames()) {
        int required = requiredResourceAmountForLevel(_client.currentLevel(),
            resource);

        if (resource == "food" || required <= 0)
            continue;
        for (int count = 0; count < required; count++) {
            std::cout << "Objective: Setting " << resource << std::endl;
            if (!_client.set(resource)) {
                std::cout << "Objective: Set " << resource
                    << " failed, continuing demo" << std::endl;
            }
        }
    }
    if (!processCoordination())
        return false;
    return true;
}

bool DemoAi::coordinateIncantation()
{
    const int maxWaitAttempts = 160;
    int startingLevel = _client.currentLevel();

    if (_expansion.requiredPlayers() <= 1) {
        std::cout << "Coordination: one player required, starting incantation"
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
        if (_coordination.activeRequestId() == 0)
            return false;
        std::cout << "Coordination: waiting for team (attempt "
            << attempt << "/" << maxWaitAttempts << ")" << std::endl;
        if (!_coordination.repeatIncantationRequest())
            return fail("could not repeat incantation request");
        if (!processCoordination())
            return false;
        usleep(200000);
    }
    return fail("not enough participants for incantation");
}

bool DemoAi::runFollower()
{
    std::cout << "Objective: Starting follower AI" << std::endl;
    while (_client.currentLevel() < 2) {
        std::cout << "Objective: Follower preparing level 2" << std::endl;
        if (!ensureFood())
            return false;
        if (_client.currentLevel() >= 2)
            break;
        if (!prepareCurrentLevelResources())
            return false;
        if (_client.currentLevel() >= 2)
            break;
        if (!coordinateIncantation())
            return false;
    }
    _coordination.setObjective("following_incantation_requests");
    while (_client.isAlive()) {
        int levelBefore = _client.currentLevel();

        if (_coordination.activeRequestId() != 0
            && _coordination.activeRequestLevel() < _client.currentLevel())
            _coordination.resetIncantation();
        if (!processCoordination())
            return false;
        if (_client.currentLevel() > levelBefore) {
            _coordination.resetIncantation();
            continue;
        }
        if (_coordination.activeRequestId() == 0 && !ensureFood())
            return false;
        if (_coordination.activeRequestId() != 0) {
            usleep(500000);
            std::string inventory = _client.inventory();

            std::cout << "Inventory: " << inventory << std::endl;
            if (_client.currentLevel() > levelBefore)
                _coordination.resetIncantation();
        }
    }
    return true;
}

bool DemoAi::run()
{
    try {
        if (!_canSpawnTeammates)
            return runFollower();
        std::cout << "Objective: Starting continuous level demo"
            << std::endl;
        while (_client.isAlive()) {
            if (_client.currentLevel() > maxIncantationLevel()) {
                std::cout << "Objective: Maximum level reached, surviving"
                    << std::endl;
                if (!ensureFood() || !processCoordination())
                    break;
                continue;
            }
            std::cout << "Objective: Preparing level "
                << _client.currentLevel() + 1 << std::endl;
            if (!ensureTeamCapacity() || !ensureFood()
                || !prepareCurrentLevelResources()) {
                if (!_client.isAlive())
                    break;
                return false;
            }
            std::cout << "Objective: Starting incantation" << std::endl;
            if (!coordinateIncantation()) {
                if (!_client.isAlive())
                    break;
                return fail("incantation rejected by server");
            }
        }
        std::cout << "Objective: AI stopped at level "
            << _client.currentLevel() << std::endl;
        cleanupSpawnedTeammates();
        return true;
    } catch (const std::exception &error) {
        cleanupSpawnedTeammates();
        return fail(error.what());
    }
}
