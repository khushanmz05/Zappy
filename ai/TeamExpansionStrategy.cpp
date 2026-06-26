#include "TeamExpansionStrategy.hpp"

TeamExpansionStrategy::TeamExpansionStrategy(AiClient &client)
    : _client(client)
{
}

bool TeamExpansionStrategy::refreshCapacity(int activePlayers)
{
    if (activePlayers < 1)
        activePlayers = 1;
    _activePlayers = activePlayers;
    _availableSlots = _client.connectNbr();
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
    int needed = missingPlayers() - _availableSlots;

    if (needed < 0)
        return 0;
    return needed;
}

bool TeamExpansionStrategy::needsAdditionalSlots() const
{
    return additionalSlotsNeeded() > 0;
}
