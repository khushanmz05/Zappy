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
    bool processPendingBroadcasts();
    bool moveTowardBroadcast(int direction);

private:
    AiClient &_client;
    std::string _team;
    std::string _sender;
    std::string _objective;
    std::set<int> _seenRequests;

    bool handleTeamMessage(const AiClient::BroadcastMessage &broadcast);
};
