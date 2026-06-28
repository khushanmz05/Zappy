#include "CoordinationState.hpp"
#include "AiLog.hpp"
#include "IncantationRules.hpp"
#include <algorithm>
#include <iostream>
#include <sstream>

static int senderPriority(const std::string &sender)
{
    std::size_t position = sender.find_last_of('-');
    std::string number;

    if (position == std::string::npos || position + 1 >= sender.size())
        return -1;
    number = sender.substr(position + 1);
    for (char character : number) {
        if (character < '0' || character > '9')
            return -1;
    }
    return std::stoi(number);
}

static std::vector<std::string> splitLookTiles(const std::string &lookResponse)
{
    std::vector<std::string> tiles;
    std::size_t begin = lookResponse.find('[');
    std::size_t end = lookResponse.rfind(']');
    std::string content;
    std::string tile;
    std::istringstream stream;

    if (begin == std::string::npos || end == std::string::npos || end <= begin)
        return tiles;
    content = lookResponse.substr(begin + 1, end - begin - 1);
    stream.str(content);
    while (std::getline(stream, tile, ',')) {
        while (!tile.empty() && tile.front() == ' ')
            tile.erase(tile.begin());
        while (!tile.empty() && tile.back() == ' ')
            tile.pop_back();
        tiles.push_back(tile);
    }
    return tiles;
}

static bool tileContainsFood(const std::string &tile)
{
    std::istringstream stream(tile);
    std::string resource;

    while (stream >> resource) {
        if (resource == "food")
            return true;
    }
    return false;
}

static int firstVisibleFoodTile(const std::string &lookResponse)
{
    std::vector<std::string> tiles = splitLookTiles(lookResponse);

    for (std::size_t index = 0; index < tiles.size(); index++) {
        if (tileContainsFood(tiles[index]))
            return static_cast<int>(index);
    }
    return -1;
}

static bool moveTowardLookTile(AiClient &client, int tileIndex)
{
    int distance = 0;
    int rowStart = 0;
    int offset = 0;

    if (tileIndex <= 0)
        return true;
    while ((distance + 1) * (distance + 1) <= tileIndex)
        distance++;
    rowStart = distance * distance;
    offset = tileIndex - rowStart;
    if (offset < distance)
        return client.right() && client.forward() && client.left();
    if (offset > distance)
        return client.left() && client.forward() && client.right();
    return client.forward();
}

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
    _participantsReady = false;
    _pendingZeroDirectionRequest = 0;
    _coordinatorSender.clear();
    _arrivedParticipants.clear();
    _teammateObjectives.clear();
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
    _participantsReady = false;
    _objective = "gathering_for_incantation";
    _arrivedParticipants.clear();
    _arrivedParticipants.push_back(_sender);
    message = makeIncantationRequestMessage(_team, _sender,
        _client.currentLevel(), requestId);
    aiDebugLog() << "Coordination: requesting incantation "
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
    bool hasRequest = false;
    AiClient::BroadcastMessage bestRequest;
    TeamMessage bestMessage;

    while (_client.hasBroadcastMessage()) {
        AiClient::BroadcastMessage broadcast = _client.popBroadcastMessage();
        TeamMessage message;

        if (parseTeamMessage(broadcast.message, message)
            && message.team == _team && message.sender != _sender
            && message.type == "incantation_request") {
            if (!hasRequest || shouldPreferQueuedRequest(message, bestMessage)) {
                bestRequest = broadcast;
                bestMessage = message;
                hasRequest = true;
            }
            continue;
        }
        if (handleTeamMessage(broadcast))
            handled = true;
    }
    if (hasRequest && handleTeamMessage(bestRequest))
        handled = true;
    return handled;
}

bool CoordinationState::moveTowardBroadcast(int direction)
{
    aiDebugLog() << "Coordination: moving toward broadcast direction "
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
    int targetFood = minimumFood < 1 ? 1 : minimumFood;
    int maxAttempts = _client.mapWidth() * _client.mapHeight() / 2;
    std::string inventory = _client.inventory();
    int food = AiClient::foodAmountFromInventory(inventory);

    if (maxAttempts < 10)
        maxAttempts = 10;
    aiDebugLog() << "Coordination: food " << food << std::endl;
    if (food >= targetFood)
        return true;
    _objective = "searching_food";
    aiDebugLog() << "Coordination: food is low, searching food" << std::endl;
    for (int attempt = 1; attempt <= maxAttempts && food < targetFood;
        attempt++) {
        std::string look = _client.look();

        if (!_client.isAlive()) {
            _objective = previousObjective;
            return false;
        }
        int foodTile = firstVisibleFoodTile(look);

        if (foodTile == 0) {
            if (!_client.take("food")) {
                if (!_client.isAlive()) {
                    _objective = previousObjective;
                    return false;
                }
                continue;
            }
            inventory = _client.inventory();
            food = AiClient::foodAmountFromInventory(inventory);
            aiDebugLog() << "Coordination: food " << food << std::endl;
            continue;
        }
        if (foodTile > 0) {
            if (!moveTowardLookTile(_client, foodTile)) {
                _objective = previousObjective;
                return false;
            }
            continue;
        }
        if (attempt % _client.mapWidth() == 0 && !_client.right()) {
            _objective = previousObjective;
            return false;
        }
        if (!_client.forward()) {
            _objective = previousObjective;
            return false;
        }
    }
    _objective = previousObjective;
    return food >= targetFood && _client.isAlive();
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

int CoordinationState::knownPlayerCountAtLevel(int level) const
{
    int count = 0;

    if (_client.currentLevel() == level)
        count++;
    for (const auto &entry : _teammateLevels) {
        if (entry.second == level)
            count++;
    }
    return count;
}

bool CoordinationState::participantsReady() const
{
    return _participantsReady;
}

bool CoordinationState::senderHasPriority(const std::string &left,
    const std::string &right) const
{
    int leftPriority = senderPriority(left);
    int rightPriority = senderPriority(right);

    if (leftPriority >= 0 && rightPriority >= 0)
        return leftPriority < rightPriority;
    return left < right;
}

bool CoordinationState::shouldAcceptRequest(
    const TeamMessage &message) const
{
    if (_activeRequestId == 0 || _coordinatorSender.empty())
        return true;
    if (message.requestId == _activeRequestId)
        return true;
    if (message.sender == _coordinatorSender)
        return true;
    return senderHasPriority(message.sender, _coordinatorSender);
}

bool CoordinationState::shouldPreferQueuedRequest(
    const TeamMessage &left, const TeamMessage &right) const
{
    if (left.sender == right.sender)
        return true;
    return senderHasPriority(left.sender, right.sender);
}


bool CoordinationState::isCoordinatorObjective(
    const std::string &objective) const
{
    return objective == "requesting_incantation"
        || objective == "gathering_for_incantation"
        || objective == "participants_ready";
}

bool CoordinationState::hasLowerSameLevelTeammate() const
{
    int level = _client.currentLevel();

    for (const auto &entry : _teammateLevels) {
        auto objective = _teammateObjectives.find(entry.first);

        if (entry.second != level || !senderHasPriority(entry.first, _sender))
            continue;
        if (objective != _teammateObjectives.end()
            && isCoordinatorObjective(objective->second))
            return true;
    }
    return false;
}

void CoordinationState::rememberTeammate(const std::string &sender, int level,
    const std::string &objective)
{
    if (std::find(_knownTeammates.begin(), _knownTeammates.end(), sender)
        == _knownTeammates.end())
        _knownTeammates.push_back(sender);
    if (level > 0)
        _teammateLevels[sender] = level;
    if (!objective.empty())
        _teammateObjectives[sender] = objective;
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
    aiDebugLog() << "Coordination: arrived for request "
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
        aiDebugLog() << "Coordination: waiting for participants ("
            << arrivedParticipantCount() << "/" << required << ")"
            << std::endl;
        return true;
    }
    _participantsReady = true;
    _objective = "participants_ready";
    aiDebugLog() << "Coordination: enough participants, ready to start"
        << std::endl;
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
    if (message.type == "incantation_request") {
        rememberTeammate(message.sender, message.level,
            "gathering_for_incantation");
        if (message.level != _client.currentLevel())
            return false;
        if (!shouldAcceptRequest(message)) {
            aiDebugLog() << "Coordination: ignoring lower priority request "
                << message.requestId << " from " << message.sender << std::endl;
            return false;
        }
        if (_isCoordinator && _activeRequestId > 0
            && message.requestId != _activeRequestId) {
            aiDebugLog() << "Coordination: yielding to request "
                << message.requestId << " from " << message.sender << std::endl;
            _arrivedParticipants.clear();
        }
        if (_objective == "waiting_for_incantation"
            && message.requestId == _activeRequestId)
            return false;
        if (AiClient::foodAmountFromInventory(_client.inventory()) < 6) {
            aiDebugLog() << "Coordination: ignoring request "
                << message.requestId << " until food is safe" << std::endl;
            return false;
        }
        _seenRequests.insert(message.requestId);
        _activeRequestId = message.requestId;
        _activeRequestLevel = message.level;
        _coordinatorSender = message.sender;
        _isCoordinator = false;
        _incantationStarted = false;
        _objective = "joining_incantation";
        aiDebugLog() << "Coordination: request " << message.requestId
            << " from " << message.sender << " direction "
            << broadcast.direction << std::endl;
        if (broadcast.direction == 0) {
            _pendingZeroDirectionRequest = message.requestId;
            return confirmArrival();
        }
        _pendingZeroDirectionRequest = 0;
        if (!maintainFood(6))
            return false;
        if (!moveTowardBroadcast(broadcast.direction))
            return false;
        return true;
    }
    if (message.type == "status") {
        rememberTeammate(message.sender, message.level, message.objective);
        if (_isCoordinator && hasArrivedParticipant(message.sender)
            && message.objective != "waiting_for_incantation") {
            _arrivedParticipants.erase(std::remove(_arrivedParticipants.begin(),
                _arrivedParticipants.end(), message.sender),
                _arrivedParticipants.end());
            _participantsReady = false;
            aiDebugLog() << "Coordination: teammate " << message.sender
                << " left request " << _activeRequestId << std::endl;
        }
        aiDebugLog() << "Coordination: teammate " << message.sender
            << " level " << message.level << " objective "
            << message.objective << std::endl;
        return false;
    }
    if (message.type == "arrived") {
        rememberTeammate(message.sender, message.level,
            "waiting_for_incantation");
        if (!_isCoordinator)
            return false;
        if (message.requestId != _activeRequestId)
            return false;
        if (hasArrivedParticipant(message.sender))
            return false;
        _arrivedParticipants.push_back(message.sender);
        aiDebugLog() << "Coordination: teammate " << message.sender
            << " arrived for request " << message.requestId << " ("
            << arrivedParticipantCount() << " participant(s))" << std::endl;
        return startIncantationIfReady();
    }
    return false;
}
