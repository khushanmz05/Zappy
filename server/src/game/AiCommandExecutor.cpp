#include "AiCommandExecutor.hpp"
#include "GuiBroadcaster.hpp"

#include <array>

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

    switch (command.getType()) {
        case CommandType::Inventory:
            response = inventory(client);
            break;
        case CommandType::Look:
            response = look(client);
            break;
        case CommandType::Forward:
        case CommandType::Right:
        case CommandType::Left:
            response = move(client, command.getType());
            break;
        case CommandType::Take:
            response = take(client, command.getArgument());
            break;
        case CommandType::Set:
            response = set(client, command.getArgument());
            break;
        case CommandType::ConnectNbr:
            response = connectNbr(client);
            break;
        default:
            break;
    }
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
