#include "TeamExpansionStrategy.hpp"
#include <iostream>

TeamExpansionStrategy::TeamExpansionStrategy(AiClient &client)
    : _client(client)
{
}

bool TeamExpansionStrategy::refreshCapacity(int activePlayers)
{
    int previousActivePlayers = _activePlayers;
    int previousAvailableSlots = _availableSlots;

    if (activePlayers < 1)
        activePlayers = 1;
    _activePlayers = activePlayers;
    _availableSlots = _client.connectNbr();
    if (_capacityInitialized && _pendingEggs > 0) {
        int createdSlots = _availableSlots - previousAvailableSlots;
        int connectedPlayers = _activePlayers - previousActivePlayers;
        int completedEggs = createdSlots;

        if (completedEggs < 0)
            completedEggs = 0;
        if (connectedPlayers > completedEggs)
            completedEggs = connectedPlayers;
        if (completedEggs > _pendingEggs)
            completedEggs = _pendingEggs;
        _pendingEggs -= completedEggs;
    }
    _capacityInitialized = true;
    return _client.isAlive();
}

int TeamExpansionStrategy::requiredPlayers() const
{
    const int requiredByLevel[] = {0, 1, 2, 2, 4, 4, 6, 6};
    int level = _client.currentLevel();

    if (level < 1 || level > 7)
        return 0;
    return requiredByLevel[level];
}

int TeamExpansionStrategy::activePlayers() const
{
    return _activePlayers;
}

int TeamExpansionStrategy::availableSlots() const
{
    return _availableSlots;
}

int TeamExpansionStrategy::missingPlayers() const
{
    int missing = requiredPlayers() - _activePlayers;

    if (missing < 0)
        return 0;
    return missing;
}

int TeamExpansionStrategy::additionalSlotsNeeded() const
{
    int needed = missingPlayers() - _availableSlots - _pendingEggs;

    if (needed < 0)
        return 0;
    return needed;
}

bool TeamExpansionStrategy::needsAdditionalSlots() const
{
    return additionalSlotsNeeded() > 0;
}

bool TeamExpansionStrategy::createEggIfNeeded()
{
    if (!needsAdditionalSlots()) {
        std::cout << "Expansion: no additional egg needed" << std::endl;
        return true;
    }
    std::cout << "Expansion: creating one egg" << std::endl;
    if (!_client.fork()) {
        std::cout << "Expansion: Fork rejected" << std::endl;
        return false;
    }
    _pendingEggs++;
    std::cout << "Expansion: egg creation pending (" << _pendingEggs
        << ")" << std::endl;
    return true;
}

int TeamExpansionStrategy::pendingEggs() const
{
    return _pendingEggs;
}
