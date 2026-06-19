#include "GuiProtocol.hpp"

#include <sstream>

std::string GuiProtocol::makeMsz(const Config &config)
{
    return "msz " + std::to_string(config.width) + " " + std::to_string(config.height) + "\n";
}

std::string GuiProtocol::makeBct(const World &world, int x, int y)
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

std::string GuiProtocol::makeMct(const World &world)
{
    std::string response;

    for (int y = 0; y < world.getHeight(); ++y) {
        for (int x = 0; x < world.getWidth(); ++x)
            response += makeBct(world, x, y);
    }
    return response;
}

std::string GuiProtocol::makeTna(const Config &config)
{
    std::string response;

    for (const auto &team : config.teams)
        response += "tna " + team + "\n";
    return response;
}

std::string GuiProtocol::makeSgt(const Config &config)
{
    return "sgt " + std::to_string(config.freq) + "\n";
}

bool GuiProtocol::parseBct(const Config &config, const std::string &line,
    int &x, int &y)
{
    std::istringstream stream(line);
    std::string command;
    std::string extra;

    if (!(stream >> command >> x >> y))
        return false;
    if (stream >> extra)
        return false;
    return x >= 0 && y >= 0 && x < config.width && y < config.height;
}

std::string GuiProtocol::handleCommand(const Config &config, const World &world,
    const std::string &line)
{
    int x = 0;
    int y = 0;

    if (line == "msz")
        return makeMsz(config);
    if (line == "mct")
        return makeMct(world);
    if (line == "tna")
        return makeTna(config);
    if (line == "sgt")
        return makeSgt(config);
    if (line.rfind("bct", 0) == 0) {
        if (!parseBct(config, line, x, y))
            return "sbp\n";
        return makeBct(world, x, y);
    }
    return "suc\n";
}