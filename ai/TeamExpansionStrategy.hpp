#pragma once

#include "AiClient.hpp"

class TeamExpansionStrategy {
public:
    explicit TeamExpansionStrategy(AiClient &client);

    bool refreshCapacity(int activePlayers);
    int requiredPlayers() const;
    int activePlayers() const;
    int availableSlots() const;
    int missingPlayers() const;
    int additionalSlotsNeeded() const;
    bool needsAdditionalSlots() const;
    bool createEggIfNeeded();
    int pendingEggs() const;

private:
    AiClient &_client;
    int _activePlayers = 1;
    int _availableSlots = 0;
    int _pendingEggs = 0;
    bool _capacityInitialized = false;
};
