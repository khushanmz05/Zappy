#include "GuiProtocol.hpp"

#include <cctype>
#include <sstream>

std::string GuiProtocol::getCommandName(const std::string &line)
{
    std::istringstream stream(line);
    std::string command;

    stream >> command;
    return command;
}

GuiProtocol::CommandType GuiProtocol::getCommandType(const std::string &line)
{
    std::string command = getCommandName(line);

    if (command == "msz")
        return CommandType::Msz;
    if (command == "bct")
        return CommandType::Bct;
    if (command == "mct")
        return CommandType::Mct;
    if (command == "tna")
        return CommandType::Tna;
    if (command == "sgt")
        return CommandType::Sgt;
    if (command == "sst")
        return CommandType::Sst;
    if (command == "ppo")
        return CommandType::Ppo;
    if (command == "plv")
        return CommandType::Plv;
    if (command == "pin")
        return CommandType::Pin;
    if (command == "jfk")
        return CommandType::Jfk;
    if (command == "jee")
        return CommandType::Jee;
    return CommandType::Unknown;
}

bool GuiProtocol::isNumber(const std::string &str)
{
    if (str.empty())
        return false;
    for (char c : str) {
        if (!std::isdigit(static_cast<unsigned char>(c)))
            return false;
    }
    return true;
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

bool GuiProtocol::parseSst(const std::string &line, int &freq)
{
    std::istringstream stream(line);
    std::string command;
    std::string extra;

    if (!(stream >> command >> freq))
        return false;
    if (command != "sst")
        return false;
    if (stream >> extra)
        return false;
    return freq > 0;
}

bool GuiProtocol::parsePlayerId(const std::string &line,
    const std::string &name, int &id)
{
    std::istringstream stream(line);
    std::string command;
    std::string token;
    std::string extra;

    if (!(stream >> command >> token))
        return false;
    if (command != name || token.size() < 2 || token[0] != '#')
        return false;
    if (stream >> extra || !isNumber(token.substr(1)))
        return false;
    id = std::stoi(token.substr(1));
    return id > 0;
}

const PlayerState *GuiProtocol::findPlayer(
    const std::vector<PlayerState> &players, int id)
{
    for (const auto &player : players) {
        if (player.id == id)
            return &player;
    }
    return nullptr;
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

std::string GuiProtocol::makePpo(const PlayerState &player)
{
    return "ppo #" + std::to_string(player.id) + " "
        + std::to_string(player.x) + " " + std::to_string(player.y)
        + " " + std::to_string(player.orientation) + "\n";
}

std::string GuiProtocol::makePlv(const PlayerState &player)
{
    return "plv #" + std::to_string(player.id) + " "
        + std::to_string(player.level) + "\n";
}

std::string GuiProtocol::makePin(const PlayerState &player)
{
    std::string response = "pin #" + std::to_string(player.id) + " "
        + std::to_string(player.x) + " " + std::to_string(player.y);

    for (std::size_t i = 0; i < PlayerState::ResourceCount; ++i)
        response += " " + std::to_string(player.inventory[i]);
    return response + "\n";
}

std::string GuiProtocol::makeSst(int freq)
{
    return "sst " + std::to_string(freq) + "\n";
}

std::string GuiProtocol::handleMsz(const Config &config)
{
    return "msz " + std::to_string(config.width) + " "
        + std::to_string(config.height) + "\n";
}

std::string GuiProtocol::handleBct(const Config &config, const World &world,
    const std::string &line)
{
    int x = 0;
    int y = 0;

    if (!parseBct(config, line, x, y))
        return "sbp\n";
    return makeBct(world, x, y);
}

std::string GuiProtocol::handleMct(const World &world)
{
    std::string response;

    for (int y = 0; y < world.getHeight(); ++y) {
        for (int x = 0; x < world.getWidth(); ++x)
            response += makeBct(world, x, y);
    }
    return response;
}

std::string GuiProtocol::handleTna(const Config &config)
{
    std::string response;

    for (const auto &team : config.teams)
        response += "tna " + team + "\n";
    return response;
}

std::string GuiProtocol::handleSgt(const Config &config)
{
    return "sgt " + std::to_string(config.freq) + "\n";
}

std::string GuiProtocol::handleSst(Config &config, const std::string &line)
{
    int freq = 0;

    if (!parseSst(line, freq))
        return "sbp\n";
    config.freq = freq;
    return makeSst(config.freq);
}

std::string GuiProtocol::handlePpo(const std::vector<PlayerState> &players,
    const std::string &line)
{
    int id = 0;
    const PlayerState *player = nullptr;

    if (!parsePlayerId(line, "ppo", id))
        return "sbp\n";
    player = findPlayer(players, id);
    if (player == nullptr)
        return "sbp\n";
    return makePpo(*player);
}

std::string GuiProtocol::handlePlv(const std::vector<PlayerState> &players,
    const std::string &line)
{
    int id = 0;
    const PlayerState *player = nullptr;

    if (!parsePlayerId(line, "plv", id))
        return "sbp\n";
    player = findPlayer(players, id);
    if (player == nullptr)
        return "sbp\n";
    return makePlv(*player);
}

std::string GuiProtocol::handlePin(const std::vector<PlayerState> &players,
    const std::string &line)
{
    int id = 0;
    const PlayerState *player = nullptr;

    if (!parsePlayerId(line, "pin", id))
        return "sbp\n";
    player = findPlayer(players, id);
    if (player == nullptr)
        return "sbp\n";
    return makePin(*player);
}

std::string GuiProtocol::handleJfk(std::vector<PlayerState> &players,
    const std::string &line)
{
    int id = 0;
    PlayerState *player = nullptr;

    if (!parsePlayerId(line, "jfk", id))
        return "sbp\n";

    for (std::vector<PlayerState>::iterator it = players.begin();
         it != players.end(); ++it) {
        if (it->id == id) {
            player = &(*it);
            break;
        }
         }

    if (player == nullptr)
        return "sbp\n";

    player->skin = PlayerSkin::Jee;
    return "jfk #" + std::to_string(id) + "\n";
}

std::string GuiProtocol::handleJee(std::vector<PlayerState> &players,
    const std::string &line)
{
    int id = 0;
    PlayerState *player = nullptr;

    if (!parsePlayerId(line, "jee", id))
        return "sbp\n";

    for (std::vector<PlayerState>::iterator it = players.begin();
         it != players.end(); ++it) {
        if (it->id == id) {
            player = &(*it);
            break;
        }
         }

    if (player == nullptr)
        return "sbp\n";

    player->skin = PlayerSkin::Jee;
    return "jee #" + std::to_string(id) + "\n";
}

std::string GuiProtocol::handleCommand(Config &config, const World &world,
                                       std::vector<PlayerState> &players, const std::string &line)
{
    switch (getCommandType(line)) {
        case CommandType::Msz:
            return handleMsz(config);
        case CommandType::Bct:
            return handleBct(config, world, line);
        case CommandType::Mct:
            return handleMct(world);
        case CommandType::Tna:
            return handleTna(config);
        case CommandType::Sgt:
            return handleSgt(config);
        case CommandType::Sst:
            return handleSst(config, line);
        case CommandType::Ppo:
            return handlePpo(players, line);
        case CommandType::Plv:
            return handlePlv(players, line);
        case CommandType::Pin:
            return handlePin(players, line);
        case CommandType::Jfk:
            return handleJfk(players, line);
        case CommandType::Jee:
            return handleJee(players, line);
        default:
            return "suc\n";
    }
}