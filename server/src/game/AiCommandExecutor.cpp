#include "AiCommandExecutor.hpp"
#include "GuiBroadcaster.hpp"

#include <array>
#include <vector>

struct IncantationRequirement {
    int players;
    std::array<int, 7> resources;
};

static const std::array<IncantationRequirement, 8> REQUIREMENTS = {{
    {0, {0, 0, 0, 0, 0, 0, 0}},
    {1, {0, 1, 0, 0, 0, 0, 0}},
    {2, {0, 1, 1, 1, 0, 0, 0}},
    {2, {0, 2, 0, 1, 0, 2, 0}},
    {4, {0, 1, 1, 2, 0, 1, 0}},
    {4, {0, 1, 2, 1, 3, 0, 0}},
    {6, {0, 1, 2, 3, 0, 1, 0}},
    {6, {0, 2, 2, 2, 2, 2, 1}}
}};

static const std::array<std::string, 7> RESOURCE_NAMES = {
    "food", "linemate", "deraumere", "sibur",
    "mendiane", "phiras", "thystame"
};

static int resourceIndex(const std::string &resource)
{
    for (std::size_t i = 0; i < RESOURCE_NAMES.size(); ++i) {
        if (RESOURCE_NAMES[i] == resource)
            return static_cast<int>(i);
    }
    return -1;
}

static int wrapCoordinate(int value, int limit)
{
    if (value < 0)
        return limit - 1;
    if (value >= limit)
        return 0;
    return value;
}

static int shortestDelta(int origin, int target, int size)
{
    int delta = target - origin;

    if (delta > size / 2)
        delta -= size;
    if (delta < -(size / 2))
        delta += size;
    return delta;
}

static int directionFromRelative(int forward, int right)
{
    if (forward == 0 && right == 0)
        return 0;
    if (forward > 0)
        return right < 0 ? 2 : (right > 0 ? 8 : 1);
    if (forward < 0)
        return right < 0 ? 4 : (right > 0 ? 6 : 5);
    return right < 0 ? 3 : 7;
}

static int forwardDelta(int orientation, int dx, int dy)
{
    if (orientation == 1)
        return -dy;
    if (orientation == 2)
        return dx;
    if (orientation == 3)
        return dy;
    return -dx;
}

static int rightDelta(int orientation, int dx, int dy)
{
    if (orientation == 1)
        return dx;
    if (orientation == 2)
        return dy;
    if (orientation == 3)
        return -dx;
    return -dy;
}

static int broadcastDirection(const PlayerState &sender,
    const PlayerState &receiver, int width, int height)
{
    int dx = shortestDelta(receiver.x, sender.x, width);
    int dy = shortestDelta(receiver.y, sender.y, height);
    int forward = forwardDelta(receiver.orientation, dx, dy);
    int right = rightDelta(receiver.orientation, dx, dy);

    return directionFromRelative(forward, right);
}

static std::string tileContent(const Tile &tile)
{
    std::string content = "player";

    for (std::size_t i = 0; i < RESOURCE_NAMES.size(); ++i) {
        for (int amount = 0; amount < tile.resources[i]; ++amount)
            content += " " + RESOURCE_NAMES[i];
    }
    return content;
}

AiCommandExecutor::AiCommandExecutor(const Config &config, World &world,
    std::vector<Client> &clients)
    : _config(config), _world(world), _clients(clients)
{
}

void AiCommandExecutor::execute(Client &client, const Command &command)
{
    std::string response = "ko\n";

    if (command.getType() == CommandType::Inventory)
        response = inventory(client);
    else if (command.getType() == CommandType::Look)
        response = look(client);
    else if (command.getType() == CommandType::Forward
        || command.getType() == CommandType::Right
        || command.getType() == CommandType::Left)
        response = move(client, command.getType());
    else if (command.getType() == CommandType::Take)
        response = take(client, command.getArgument());
    else if (command.getType() == CommandType::Set)
        response = set(client, command.getArgument());
    else if (command.getType() == CommandType::ConnectNbr)
        response = connectNbr(client);
    else if (command.getType() == CommandType::Broadcast)
        response = broadcast(client, command.getArgument());
    client.output().append(response);
}

std::string AiCommandExecutor::inventory(const Client &client) const
{
    std::string response = "[";

    for (std::size_t i = 0; i < RESOURCE_NAMES.size(); ++i) {
        if (i != 0)
            response += ", ";
        response += RESOURCE_NAMES[i] + " "
            + std::to_string(client.player().inventory[i]);
    }
    return response + "]\n";
}

std::string AiCommandExecutor::look(const Client &client) const
{
    const PlayerState &player = client.player();
    const Tile &tile = _world.getTile(player.x, player.y);

    return "[" + tileContent(tile) + "]\n";
}

std::string AiCommandExecutor::move(Client &client, CommandType type)
{
    PlayerState &player = client.player();

    if (type == CommandType::Right)
        player.orientation = player.orientation % 4 + 1;
    if (type == CommandType::Left)
        player.orientation = (player.orientation + 2) % 4 + 1;
    if (type == CommandType::Forward) {
        if (player.orientation == 1)
            --player.y;
        if (player.orientation == 2)
            ++player.x;
        if (player.orientation == 3)
            ++player.y;
        if (player.orientation == 4)
            --player.x;
        player.x = wrapCoordinate(player.x, _world.getWidth());
        player.y = wrapCoordinate(player.y, _world.getHeight());
    }
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePpo(player));
    return "ok\n";
}

std::string AiCommandExecutor::take(Client &client,
    const std::string &resource)
{
    int index = resourceIndex(resource);
    PlayerState &player = client.player();
    Tile &tile = _world.getTile(player.x, player.y);

    if (index < 0 || tile.resources[index] <= 0)
        return "ko\n";
    --tile.resources[index];
    ++player.inventory[static_cast<std::size_t>(index)];
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePgt(player, index));
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePin(player));
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makeBct(_world, player.x, player.y));
    return "ok\n";
}

std::string AiCommandExecutor::set(Client &client,
    const std::string &resource)
{
    int index = resourceIndex(resource);
    PlayerState &player = client.player();
    Tile &tile = _world.getTile(player.x, player.y);

    if (index < 0
        || player.inventory[static_cast<std::size_t>(index)] <= 0)
        return "ko\n";
    --player.inventory[static_cast<std::size_t>(index)];
    ++tile.resources[index];
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePdr(player, index));
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePin(player));
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makeBct(_world, player.x, player.y));
    return "ok\n";
}

int AiCommandExecutor::getConnectedPlayers(const std::string &team) const
{
    int connected = 0;

    for (const auto &client : _clients) {
        if (client.getType() == ClientType::Ai && client.hasPlayer()
            && client.isAlive() && client.player().team == team)
            ++connected;
    }
    return connected;
}

std::string AiCommandExecutor::connectNbr(const Client &client) const
{
    int available = _config.clientsNb
        - getConnectedPlayers(client.player().team);

    if (available < 0)
        available = 0;
    return std::to_string(available) + "\n";
}

std::string AiCommandExecutor::broadcast(Client &sender,
    const std::string &message)
{
    for (auto &receiver : _clients) {
        if (!receiver.isAlive() || !receiver.isAuthenticated()
            || receiver.getType() != ClientType::Ai || !receiver.hasPlayer()
            || receiver.player().id == sender.player().id)
            continue;
        int direction = broadcastDirection(sender.player(), receiver.player(),
            _world.getWidth(), _world.getHeight());
        receiver.output().append("message " + std::to_string(direction)
            + ", " + message + "\n");
    }
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makePbc(sender.player(), message));
    return "ok\n";
}

std::vector<Client *> AiCommandExecutor::getIncantationPlayers(
    const PlayerState &player)
{
    std::vector<Client *> players;

    for (auto &candidate : _clients) {
        if (candidate.getType() != ClientType::Ai || !candidate.hasPlayer()
            || !candidate.isAlive() || candidate.shouldCloseAfterWrite())
            continue;
        PlayerState &state = candidate.player();
        if (state.x == player.x && state.y == player.y
            && state.level == player.level)
            players.push_back(&candidate);
    }
    return players;
}

Client *AiCommandExecutor::findPlayer(int playerId)
{
    for (auto &client : _clients) {
        if (client.hasPlayer() && client.player().id == playerId)
            return &client;
    }
    return nullptr;
}

int AiCommandExecutor::findIncantation(int initiatorId) const
{
    for (std::size_t i = 0; i < _incantations.size(); ++i) {
        if (_incantations[i].initiatorId == initiatorId)
            return static_cast<int>(i);
    }
    return -1;
}

bool AiCommandExecutor::hasRequiredResources(
    const IncantationState &state) const
{
    const Tile &tile = _world.getTile(state.x, state.y);
    const auto &resources = REQUIREMENTS[state.level].resources;

    for (std::size_t i = 0; i < resources.size(); ++i) {
        if (tile.resources[i] < resources[i])
            return false;
    }
    return true;
}

bool AiCommandExecutor::participantsAreValid(
    const IncantationState &state) const
{
    for (int id : state.playerIds) {
        const Client *participant = nullptr;

        for (const auto &client : _clients) {
            if (client.hasPlayer() && client.player().id == id)
                participant = &client;
        }
        if (participant == nullptr || !participant->isAlive()
            || participant->shouldCloseAfterWrite())
            return false;
        const PlayerState &player = participant->player();
        if (player.x != state.x || player.y != state.y
            || player.level != state.level)
            return false;
    }
    return static_cast<int>(state.playerIds.size())
        >= REQUIREMENTS[state.level].players;
}

void AiCommandExecutor::freezePlayers(const IncantationState &state,
    bool frozen)
{
    for (int id : state.playerIds) {
        Client *participant = findPlayer(id);

        if (participant != nullptr)
            participant->setFrozen(frozen);
    }
}

bool AiCommandExecutor::startIncantation(Client &client)
{
    PlayerState &player = client.player();

    if (player.level < 1 || player.level >= 8)
        return false;
    std::vector<Client *> players = getIncantationPlayers(player);
    if (static_cast<int>(players.size()) < REQUIREMENTS[player.level].players)
        return false;
    IncantationState state = {player.id, player.x, player.y,
        player.level, {}};
    for (Client *participant : players)
        state.playerIds.push_back(participant->player().id);
    if (!hasRequiredResources(state))
        return false;
    _incantations.push_back(state);
    freezePlayers(state, true);
    for (Client *participant : players)
        participant->output().append("Elevation underway\n");
    GuiBroadcaster::send(_clients, GuiBroadcaster::makePic(state.x,
        state.y, state.level, state.playerIds));
    return true;
}

void AiCommandExecutor::sendIncantationFailure(
    const IncantationState &state)
{
    for (int id : state.playerIds) {
        Client *participant = findPlayer(id);

        if (participant != nullptr && participant->isAlive())
            participant->output().append("ko\n");
    }
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makePie(state.x, state.y, false));
}

void AiCommandExecutor::sendIncantationSuccess(
    const IncantationState &state)
{
    Tile &tile = _world.getTile(state.x, state.y);
    const auto &resources = REQUIREMENTS[state.level].resources;

    for (std::size_t i = 0; i < resources.size(); ++i)
        tile.resources[i] -= resources[i];
    for (int id : state.playerIds) {
        Client *participant = findPlayer(id);

        if (participant == nullptr)
            continue;
        participant->player().level = state.level + 1;
        participant->output().append("Current level: "
            + std::to_string(state.level + 1) + "\n");
        GuiBroadcaster::send(_clients,
            GuiBroadcaster::makePlv(participant->player()));
    }
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makeBct(_world, state.x, state.y));
    GuiBroadcaster::send(_clients,
        GuiBroadcaster::makePie(state.x, state.y, true));
}

void AiCommandExecutor::finishIncantation(Client &client)
{
    int index = findIncantation(client.player().id);

    if (index < 0) {
        client.output().append("ko\n");
        return;
    }
    IncantationState state = _incantations[static_cast<std::size_t>(index)];
    bool success = participantsAreValid(state)
        && hasRequiredResources(state);

    freezePlayers(state, false);
    if (success)
        sendIncantationSuccess(state);
    else
        sendIncantationFailure(state);
    _incantations.erase(_incantations.begin() + index);
}

void AiCommandExecutor::cancelIncantationsForPlayer(int playerId)
{
    for (std::size_t i = 0; i < _incantations.size();) {
        const IncantationState &state = _incantations[i];
        bool involved = false;

        for (int id : state.playerIds)
            involved = involved || id == playerId;
        if (!involved) {
            ++i;
            continue;
        }
        IncantationState cancelled = state;
        freezePlayers(cancelled, false);
        sendIncantationFailure(cancelled);
        _incantations.erase(_incantations.begin()
            + static_cast<std::ptrdiff_t>(i));
    }
}
