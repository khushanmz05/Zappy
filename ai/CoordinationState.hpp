#pragma once

#include "AiClient.hpp"
#include "TeamMessage.hpp"
#include <set>
#include <string>

class CoordinationState {
public:
    CoordinationState(AiClient &client, const std::string &team,
        const std::string &sender);

    void setObjective(const std::string &objective);
    const std::string &objective() const;
    bool broadcastStatus();
    bool requestIncantation(int requestId);
    bool processPendingBroadcasts();
    bool moveTowardBroadcast(int direction);
    bool maintainFood(int minimumFood);
    int activeRequestId() const;
    int arrivedParticipantCount() const;

private:
    AiClient &_client;
    std::string _team;
    std::string _sender;
    std::string _objective;
    std::string _coordinatorSender;
    int _activeRequestId = 0;
    bool _isCoordinator = false;
    bool _incantationStarted = false;
    std::set<int> _seenRequests;
    std::set<std::string> _arrivedParticipants;

    bool confirmArrival();
    bool currentTileHasFood(const std::string &lookResponse) const;
    int requiredParticipantCount() const;
    bool startIncantationIfReady();
    bool handleTeamMessage(const AiClient::BroadcastMessage &broadcast);
};
