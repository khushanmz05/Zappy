#include "GuiBroadcaster.hpp"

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
