#include "GuiBroadcaster.hpp"
#include "GuiEvents.hpp"

void GuiBroadcaster::send(std::vector<Client> &clients,
    const std::string &message)
{
    for (auto &client : clients) {
        if (client.isAlive() && client.isAuthenticated()
            && client.getType() == ClientType::Gui)
            client.output().append(message);
    }
}

std::string GuiBroadcaster::makeBct(const World &world, int x, int y)
{
    const Tile &tile = world.getTile(x, y);
    std::string response = "bct " + std::to_string(x) + " "
        + std::to_string(y);

    for (std::size_t resource = 0; resource < 7; ++resource)
        response += " " + std::to_string(tile.resources[resource]);
    return response + "\n";
}

std::string GuiBroadcaster::makePnw(const PlayerState &player)
{
    return "pnw #" + std::to_string(player.id) + " "
        + std::to_string(player.x) + " " + std::to_string(player.y)
        + " " + std::to_string(player.orientation) + " "
        + std::to_string(player.level) + " " + player.team + "\n";
}

std::string GuiBroadcaster::makePpo(const PlayerState &player)
{
    return "ppo #" + std::to_string(player.id) + " "
        + std::to_string(player.x) + " " + std::to_string(player.y)
        + " " + std::to_string(player.orientation) + "\n";
}

std::string GuiBroadcaster::makePin(const PlayerState &player)
{
    std::string response = "pin #" + std::to_string(player.id) + " "
        + std::to_string(player.x) + " " + std::to_string(player.y);

    for (std::size_t i = 0; i < PlayerState::ResourceCount; ++i)
        response += " " + std::to_string(player.inventory[i]);
    return response + "\n";
}

std::string GuiBroadcaster::makePgt(const PlayerState &player, int resource)
{
    return "pgt #" + std::to_string(player.id) + " "
        + std::to_string(resource) + "\n";
}

std::string GuiBroadcaster::makePdr(const PlayerState &player, int resource)
{
    return "pdr #" + std::to_string(player.id) + " "
        + std::to_string(resource) + "\n";
}

std::string GuiBroadcaster::makePbc(const PlayerState &player,
    const std::string &message)
{
    return "pbc #" + std::to_string(player.id) + " " + message + "\n";
}

std::vector<PlayerState> GuiBroadcaster::getPlayers(
    const std::vector<Client> &clients)
{
    std::vector<PlayerState> players;

    for (const auto &client : clients) {
        if (client.getType() == ClientType::Ai && client.hasPlayer())
            players.push_back(client.player());
    }
    return players;
}

std::string GuiBroadcaster::makePic(int x, int y, int level,
    const std::vector<int> &playerIds)
{
    std::string response = "pic " + std::to_string(x) + " "
        + std::to_string(y) + " " + std::to_string(level);

    for (int id : playerIds)
        response += " #" + std::to_string(id);
    return response + "\n";
}

std::string GuiBroadcaster::makePie(int x, int y, bool success)
{
    return "pie " + std::to_string(x) + " " + std::to_string(y)
        + " " + std::to_string(success ? 1 : 0) + "\n";
}

std::string GuiBroadcaster::makePlv(const PlayerState &player)
{
    return "plv #" + std::to_string(player.id) + " "
        + std::to_string(player.level) + "\n";
}

