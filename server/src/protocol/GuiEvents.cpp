//
// Created by alexl on 28/06/2026.
//

#include "../../include/GuiEvents.hpp"

std::string GuiEvents::msz(const Config &config)
{
    return "msz " + std::to_string(config.width) + " "
        + std::to_string(config.height) + "\n";
}

std::string GuiEvents::bct(const World &world, int x, int y)
{
    const Tile &tile = world.getTile(x, y);

    return "bct " + std::to_string(x) + " " + std::to_string(y)
        + " " + std::to_string(tile.resources[0])
        + " " + std::to_string(tile.resources[1])
        + " " + std::to_string(tile.resources[2])
        + " " + std::to_string(tile.resources[3])
        + " " + std::to_string(tile.resources[4])
        + " " + std::to_string(tile.resources[5])
        + " " + std::to_string(tile.resources[6]) + "\n";
}

std::string GuiEvents::mct(const World &world)
{
    std::string response;

    for (int y = 0; y < world.getHeight(); ++y) {
        for (int x = 0; x < world.getWidth(); ++x)
            response += bct(world, x, y);
    }
    return response;
}

std::string GuiEvents::tna(const std::string &teamName)
{
    return "tna " + teamName + "\n";
}

std::string GuiEvents::pnw(const PlayerState &player)
{
    return "pnw #" + std::to_string(player.id)
        + " " + std::to_string(player.x)
        + " " + std::to_string(player.y)
        + " " + std::to_string(player.orientation)
        + " " + std::to_string(player.level)
        + " " + player.teamName + "\n";
}

std::string GuiEvents::ppo(const PlayerState &player)
{
    return "ppo #" + std::to_string(player.id)
        + " " + std::to_string(player.x)
        + " " + std::to_string(player.y)
        + " " + std::to_string(player.orientation) + "\n";
}

std::string GuiEvents::plv(const PlayerState &player)
{
    return "plv #" + std::to_string(player.id)
        + " " + std::to_string(player.level) + "\n";
}

std::string GuiEvents::pin(const PlayerState &player)
{
    return "pin #" + std::to_string(player.id)
        + " " + std::to_string(player.x)
        + " " + std::to_string(player.y)
        + " " + std::to_string(player.inventory[0])
        + " " + std::to_string(player.inventory[1])
        + " " + std::to_string(player.inventory[2])
        + " " + std::to_string(player.inventory[3])
        + " " + std::to_string(player.inventory[4])
        + " " + std::to_string(player.inventory[5])
        + " " + std::to_string(player.inventory[6]) + "\n";
}

std::string GuiEvents::pgt(const PlayerState &player, int resource)
{
    return "pgt #" + std::to_string(player.id)
        + " " + std::to_string(resource) + "\n";
}

std::string GuiEvents::pdr(const PlayerState &player, int resource)
{
    return "pdr #" + std::to_string(player.id)
        + " " + std::to_string(resource) + "\n";
}

std::string GuiEvents::pbc(const PlayerState &player, const std::string &message)
{
    return "pbc #" + std::to_string(player.id) + " " + message + "\n";
}

std::string GuiEvents::pic(int x, int y, int level,
    const std::vector<int> &playerIds)
{
    std::string response = "pic " + std::to_string(x)
        + " " + std::to_string(y)
        + " " + std::to_string(level);

    for (std::vector<int>::const_iterator it = playerIds.begin();
         it != playerIds.end(); ++it) {
        response += " #" + std::to_string(*it);
    }
    response += "\n";
    return response;
}

std::string GuiEvents::pie(int x, int y, bool success)
{
    return "pie " + std::to_string(x)
        + " " + std::to_string(y)
        + " " + std::to_string(success ? 1 : 0) + "\n";
}

std::string GuiEvents::pdi(const PlayerState &player)
{
    return "pdi #" + std::to_string(player.id) + "\n";
}

std::string GuiEvents::pex(const PlayerState &player)
{
    return "pex #" + std::to_string(player.id) + "\n";
}

std::string GuiEvents::pfk(const PlayerState &player)
{
    return "pfk #" + std::to_string(player.id) + "\n";
}

std::string GuiEvents::enw(int eggId, int playerId, int x, int y)
{
    return "enw #" + std::to_string(eggId)
        + " #" + std::to_string(playerId)
        + " " + std::to_string(x)
        + " " + std::to_string(y) + "\n";
}

std::string GuiEvents::ebo(int eggId)
{
    return "ebo #" + std::to_string(eggId) + "\n";
}

std::string GuiEvents::edi(int eggId)
{
    return "edi #" + std::to_string(eggId) + "\n";
}

std::string GuiEvents::seg(const std::string &teamName)
{
    return "seg " + teamName + "\n";
}

std::string GuiEvents::smg(const std::string &message)
{
    return "smg " + message + "\n";
}

std::string GuiEvents::suc()
{
    return "suc\n";
}

std::string GuiEvents::sbp()
{
    return "sbp\n";
}