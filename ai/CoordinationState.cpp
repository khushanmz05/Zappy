#include "CoordinationState.hpp"
#include "IncantationRules.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>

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

void CoordinationState::resetIncantation()
{
    _activeRequestId = 0;
    _activeRequestLevel = 0;
    _isCoordinator = false;
    _incantationStarted = false;
    _coordinatorSender.clear();
    _arrivedParticipants.clear();
    _objective = "idle";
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

bool CoordinationState::requestIncantation(int requestId)
{
    std::string message;

    if (requestId <= 0)
        return false;
    _activeRequestId = requestId;
    _activeRequestLevel = _client.currentLevel();
    _coordinatorSender = _sender;
    _isCoordinator = true;
    _incantationStarted = false;
    _objective = "gathering_for_incantation";
    _arrivedParticipants.clear();
    _arrivedParticipants.push_back(_sender);
    message = makeIncantationRequestMessage(_team, _sender,
        _client.currentLevel(), requestId);
    std::cout << "Coordination: requesting incantation "
        << requestId << std::endl;
    if (!_client.broadcast(message))
        return false;
    return startIncantationIfReady();
}

bool CoordinationState::repeatIncantationRequest()
{
    std::string message;

    if (!_isCoordinator || _activeRequestId <= 0)
        return false;
    message = makeIncantationRequestMessage(_team, _sender,
        _client.currentLevel(), _activeRequestId);
    return _client.broadcast(message);
}

bool CoordinationState::processPendingBroadcasts()
{
    bool handled = false;
    bool hasLatestRequest = false;
    AiClient::BroadcastMessage latestRequest;

    while (_client.hasBroadcastMessage()) {
        AiClient::BroadcastMessage broadcast = _client.popBroadcastMessage();
        TeamMessage message;

        if (parseTeamMessage(broadcast.message, message)
            && message.team == _team && message.sender != _sender
            && message.type == "incantation_request") {
            latestRequest = broadcast;
            hasLatestRequest = true;
            continue;
        }
        if (handleTeamMessage(broadcast))
            handled = true;
    }
    if (hasLatestRequest && handleTeamMessage(latestRequest))
        handled = true;
    return handled;
}

bool CoordinationState::moveTowardBroadcast(int direction)
{
    std::cout << "Coordination: moving toward broadcast direction "
        << direction << std::endl;
    if (direction == 0)
        return true;
    if (direction == 1)
        return _client.forward();
    if (direction == 2 || direction == 3 || direction == 4) {
        if (!_client.left())
            return false;
        return _client.forward();
    }
    if (direction == 6 || direction == 7 || direction == 8) {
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

bool CoordinationState::maintainFood(int minimumFood)
{
    std::string previousObjective = _objective;
    std::string inventory = _client.inventory();
    int food = AiClient::foodAmountFromInventory(inventory);

    std::cout << "Coordination: food " << food << std::endl;
    if (food >= minimumFood)
        return true;
    _objective = "searching_food";
    std::cout << "Coordination: food is low, searching food" << std::endl;
    std::string look = _client.look();
    bool success = false;

    if (currentTileHasFood(look))
        success = _client.take("food");
    else
        success = _client.forward();
    _objective = previousObjective;
    return success;
}

int CoordinationState::activeRequestId() const
{
    return _activeRequestId;
}

int CoordinationState::activeRequestLevel() const
{
    return _activeRequestLevel;
}

int CoordinationState::arrivedParticipantCount() const
{
    return static_cast<int>(_arrivedParticipants.size());
}

int CoordinationState::knownPlayerCount() const
{
    return static_cast<int>(_knownTeammates.size()) + 1;
}

void CoordinationState::rememberTeammate(const std::string &sender)
{
    if (std::find(_knownTeammates.begin(), _knownTeammates.end(), sender)
        != _knownTeammates.end())
        return;
    _knownTeammates.push_back(sender);
}

bool CoordinationState::hasArrivedParticipant(
    const std::string &sender) const
{
    return std::find(_arrivedParticipants.begin(), _arrivedParticipants.end(),
        sender) != _arrivedParticipants.end();
}

bool CoordinationState::confirmArrival()
{
    std::string message;

    if (_activeRequestId <= 0 || _isCoordinator)
        return false;
    message = makeArrivedMessage(_team, _sender, _activeRequestId);
    _objective = "waiting_for_incantation";
    std::cout << "Coordination: arrived for request "
        << _activeRequestId << std::endl;
    return _client.broadcast(message);
}

bool CoordinationState::currentTileHasFood(
    const std::string &lookResponse) const
{
    std::size_t begin = lookResponse.find('[');
    std::size_t end;
    std::string tile;
    std::istringstream stream;
    std::string resource;

    if (begin == std::string::npos)
        return false;
    begin++;
    end = lookResponse.find(',', begin);
    if (end == std::string::npos)
        end = lookResponse.find(']', begin);
    if (end == std::string::npos)
        return false;
    tile = lookResponse.substr(begin, end - begin);
    stream.str(tile);
    while (stream >> resource) {
        if (resource == "food")
            return true;
    }
    return false;
}

int CoordinationState::requiredParticipantCount() const
{
    return requiredPlayerCountForLevel(_client.currentLevel());
}

bool CoordinationState::startIncantationIfReady()
{
    int required = requiredParticipantCount();

    if (!_isCoordinator || _incantationStarted || required == 0)
        return false;
    if (arrivedParticipantCount() < required) {
        std::cout << "Coordination: waiting for participants ("
            << arrivedParticipantCount() << "/" << required << ")"
            << std::endl;
        return true;
    }
    _incantationStarted = true;
    _objective = "starting_incantation";
    std::cout << "Coordination: enough participants, starting incantation"
        << std::endl;
    if (!_client.incantation()) {
        _objective = "incantation_failed";
        _activeRequestId = 0;
        _activeRequestLevel = 0;
        _isCoordinator = false;
        return false;
    }
    _objective = "incantation_complete";
    _activeRequestId = 0;
    _activeRequestLevel = 0;
    _isCoordinator = false;
    std::cout << "Coordination: incantation succeeded, level "
        << _client.currentLevel() << std::endl;
    return true;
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
    rememberTeammate(message.sender);
    if (message.type == "incantation_request") {
        if (message.level < _client.currentLevel())
            return false;
        if (_isCoordinator && _activeRequestId > 0) {
            if (_sender < message.sender) {
                std::cout << "Coordination: keeping own request "
                    << _activeRequestId << std::endl;
                return false;
            }
            std::cout << "Coordination: yielding to request "
                << message.requestId << " from " << message.sender << std::endl;
            _arrivedParticipants.clear();
        }
        if (_objective == "waiting_for_incantation"
            && message.requestId == _activeRequestId)
            return false;
        _seenRequests.insert(message.requestId);
        _activeRequestId = message.requestId;
        _activeRequestLevel = message.level;
        _coordinatorSender = message.sender;
        _isCoordinator = false;
        _incantationStarted = false;
        _objective = "joining_incantation";
        std::cout << "Coordination: request " << message.requestId
            << " from " << message.sender << " direction "
            << broadcast.direction << std::endl;
        if (!maintainFood(5))
            return false;
        if (!moveTowardBroadcast(broadcast.direction))
            return false;
        if (broadcast.direction == 0)
            return confirmArrival();
        return true;
    }
    if (message.type == "status") {
        std::cout << "Coordination: teammate " << message.sender
            << " level " << message.level << " objective "
            << message.objective << std::endl;
        return true;
    }
    if (message.type == "arrived") {
        if (!_isCoordinator)
            return false;
        if (message.requestId != _activeRequestId)
            return false;
        if (hasArrivedParticipant(message.sender))
            return false;
        _arrivedParticipants.push_back(message.sender);
        std::cout << "Coordination: teammate " << message.sender
            << " arrived for request " << message.requestId << " ("
            << arrivedParticipantCount() << " participant(s))" << std::endl;
        return startIncantationIfReady();
    }
    return false;
}
