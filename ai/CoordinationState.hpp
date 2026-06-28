#pragma once

#include "AiClient.hpp"
#include "TeamMessage.hpp"
#include <map>
#include <set>
#include <string>
#include <vector>

class CoordinationState {
public:
    CoordinationState(AiClient &client, const std::string &team,
        const std::string &sender);

    void setObjective(const std::string &objective);
    void resetIncantation();
    const std::string &objective() const;
    bool broadcastStatus();
    bool requestIncantation(int requestId);
    bool repeatIncantationRequest();
    bool processPendingBroadcasts();
    bool moveTowardBroadcast(int direction);
    bool maintainFood(int minimumFood);
    int activeRequestId() const;
    int activeRequestLevel() const;
    int arrivedParticipantCount() const;
    int knownPlayerCount() const;
    int knownPlayerCountAtLevel(int level) const;
    bool hasLowerSameLevelTeammate() const;
    bool participantsReady() const;

private:
    AiClient &_client;
    std::string _team;
    std::string _sender;
    std::string _objective;
    std::string _coordinatorSender;
    int _activeRequestId = 0;
    int _activeRequestLevel = 0;
    bool _isCoordinator = false;
    bool _incantationStarted = false;
    bool _participantsReady = false;
    int _pendingZeroDirectionRequest = 0;
    std::set<int> _seenRequests;
    std::vector<std::string> _arrivedParticipants;
    std::vector<std::string> _knownTeammates;
    std::map<std::string, int> _teammateLevels;
    std::map<std::string, std::string> _teammateObjectives;

    void rememberTeammate(const std::string &sender, int level,
        const std::string &objective);
    bool isCoordinatorObjective(const std::string &objective) const;
    bool hasArrivedParticipant(const std::string &sender) const;
    bool confirmArrival();
    bool currentTileHasFood(const std::string &lookResponse) const;
    int requiredParticipantCount() const;
    bool startIncantationIfReady();
    bool senderHasPriority(const std::string &left,
        const std::string &right) const;
    bool shouldAcceptRequest(const TeamMessage &message) const;
    bool shouldPreferQueuedRequest(const TeamMessage &left,
        const TeamMessage &right) const;
    bool handleTeamMessage(const AiClient::BroadcastMessage &broadcast);
};
