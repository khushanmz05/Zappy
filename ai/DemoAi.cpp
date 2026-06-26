#include "DemoAi.hpp"

#include <cstdlib>
#include <iostream>
#include <sstream>
#include <sys/types.h>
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
    int attempts = _client.mapWidth() * _client.mapHeight() * 2;

    std::cout << "Inventory: " << inventory << std::endl;
    std::cout << "Food: " << food << std::endl;
    if (!processCoordination())
        return false;
    if (food >= 5)
        return true;
    if (!searchResource("food", attempts))
        return fail("food not found");
    if (!_client.take("food"))
        return fail("Take food failed");
    return true;
}

bool DemoAi::ensureTeamCapacity()
{
    int activePlayers = _coordination.arrivedParticipantCount();

    if (activePlayers < 1)
        activePlayers = 1;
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
    std::cout << "Expansion: started teammate process " << pid << std::endl;
    return true;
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

bool DemoAi::prepareLinemate()
{
    std::string inventory;
    int linemate = 0;

    if (!_client.take("linemate"))
        return fail("Take linemate failed");
    inventory = _client.inventory();
    std::cout << "Inventory: " << inventory << std::endl;
    if (!processCoordination())
        return false;
    linemate = resourceAmountFromInventory(inventory, "linemate");
    if (linemate <= 0)
        return fail("linemate missing from inventory");
    if (!_client.set("linemate"))
        return fail("Set linemate failed");
    return true;
}

bool DemoAi::coordinateIncantation()
{
    const int maxWaitAttempts = 20;
    int startingLevel = _client.currentLevel();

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
        if (!_coordination.maintainFood(5))
            return fail("food management failed during coordination");
        if (!processCoordination())
            return false;
    }
    return fail("not enough participants for incantation");
}

bool DemoAi::run()
{
    try {
        int attempts = _client.mapWidth() * _client.mapHeight() * 2;

        std::cout << "Objective: Starting level 2 demo" << std::endl;
        if (!ensureFood())
            return false;
        if (!ensureTeamCapacity())
            return false;
        if (!searchResource("linemate", attempts))
            return fail("linemate not found");
        if (!prepareLinemate())
            return false;
        std::cout << "Objective: Starting incantation" << std::endl;
        if (!coordinateIncantation())
            return fail("incantation rejected by server");
        std::cout << "Success: level " << _client.currentLevel()
            << " demo completed" << std::endl;
        return true;
    } catch (const std::exception &error) {
        return fail(error.what());
    }
}
