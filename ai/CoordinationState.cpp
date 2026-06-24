#include "CoordinationState.hpp"
#include <iostream>

CoordinationState::CoordinationState(AiClient &client,
    const std::string &team, const std::string &sender)
    : _client(client)
{
    _team = team;
    _sender = sender;
    _objective = "idle";
}

void CoordinationState::setObjective(const std::string &objective)
{
    _objective = objective;
}

const std::string &CoordinationState::objective() const
{
    return _objective;
}

bool CoordinationState::broadcastStatus()
{
    std::string message = makeStatusMessage(_team, _sender,
        _client.currentLevel(), _objective);

    return _client.broadcast(message);
}

bool CoordinationState::processPendingBroadcasts()
{
    bool handled = false;

    while (_client.hasBroadcastMessage()) {
        AiClient::BroadcastMessage broadcast = _client.popBroadcastMessage();

        if (handleTeamMessage(broadcast))
            handled = true;
    }
    return handled;
}

bool CoordinationState::moveTowardBroadcast(int direction)
{
    std::cout << "Coordination: moving toward broadcast direction "
        << direction << std::endl;
    if (direction == 0)
        return true;
    if (direction == 1 || direction == 2 || direction == 8)
        return _client.forward();
    if (direction == 3 || direction == 4) {
        if (!_client.left())
            return false;
        return _client.forward();
    }
    if (direction == 6 || direction == 7) {
        if (!_client.right())
            return false;
        return _client.forward();
    }
    if (direction == 5) {
        if (!_client.right())
            return false;
        if (!_client.right())
            return false;
        return _client.forward();
    }
    return false;
}

bool CoordinationState::handleTeamMessage(
    const AiClient::BroadcastMessage &broadcast)
{
    TeamMessage message;

    if (!parseTeamMessage(broadcast.message, message))
        return false;
    if (message.team != _team)
        return false;
    if (message.sender == _sender)
        return false;
    if (message.type == "incantation_request") {
        if (_seenRequests.find(message.requestId) != _seenRequests.end())
            return false;
        _seenRequests.insert(message.requestId);
        std::cout << "Coordination: request " << message.requestId
            << " from " << message.sender << " direction "
            << broadcast.direction << std::endl;
        moveTowardBroadcast(broadcast.direction);
        return true;
    }
    if (message.type == "status") {
        std::cout << "Coordination: teammate " << message.sender
            << " level " << message.level << " objective "
            << message.objective << std::endl;
        return true;
    }
    if (message.type == "arrived") {
        std::cout << "Coordination: teammate " << message.sender
            << " arrived for request " << message.requestId << std::endl;
        return true;
    }
    return false;
}
