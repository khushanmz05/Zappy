//
// Created by alexl on 15/06/2026.
//

#include "../../include/controller/WorldController.hpp"

#include <map>
#include <sstream>

void WorldController::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;

    iss >> cmd;

    typedef void (WorldController::*Handler)(std::istringstream &);

    static const std::map<std::string, Handler> handlers = {
        {"msz", &WorldController::handleMsz},
        {"bct", &WorldController::handleBct},
        {"mct", &WorldController::handleMct},
        {"tna", &WorldController::handleTna},
        {"pic", &WorldController::handlePic},
        {"pie", &WorldController::handlePie},
        {"enw", &WorldController::handleEnw},
        {"ebo", &WorldController::handleEbo},
        {"edi", &WorldController::handleEdi},
        {"seg", &WorldController::handleSeg},
        {"smg", &WorldController::handleSmg},
        {"suc", &WorldController::handleSuc},
        {"sbp", &WorldController::handleSbp},
        {"sst", &WorldController::handleSst}
    };

    std::map<std::string, Handler>::const_iterator it = handlers.find(cmd);
    if (it != handlers.end())
        (this->*(it->second))(iss);
}

void WorldController::handleMsz(std::istringstream &iss)
{
    int width = 0;
    int height = 0;

    iss >> width >> height;
    if (!iss.fail())
        _world.resize(width, height);
}

void WorldController::handleBct(std::istringstream &iss)
{
    int x = 0;
    int y = 0;
    int resources[7] = {0};

    iss >> x >> y;
    for (int i = 0; i < 7; ++i)
        iss >> resources[i];
    if (iss.fail() || !_world.isInitialized())
        return;

    Tile &tile = _world.getTile(x, y);
    tile.x = x;
    tile.y = y;
    for (int i = 0; i < 7; ++i)
        tile.resources[i] = resources[i];
}

void WorldController::handleMct(std::istringstream &iss)
{
    (void)iss;
}

void WorldController::handleTna(std::istringstream &iss)
{
    std::string teamName;

    iss >> teamName;
    if (!iss.fail() && !teamName.empty())
        _world.addTeam(teamName);
}

void WorldController::handlePic(std::istringstream &iss)
{
    int x = 0;
    int y = 0;
    int level = 0;

    iss >> x >> y >> level;
    if (iss.fail() || !_world.isInitialized())
        return;

    _world.startIncantation(x, y);
    (void)level;
}

void WorldController::handlePie(std::istringstream &iss)
{
    int x = 0;
    int y = 0;
    int result = 0;

    iss >> x >> y >> result;
    if (iss.fail() || !_world.isInitialized())
        return;

    _world.stopIncantation(x, y);
    (void)result;
}

void WorldController::handleEnw(std::istringstream &iss)
{
    std::string eggIdStr;
    std::string playerIdStr;
    int x = 0;
    int y = 0;

    iss >> eggIdStr >> playerIdStr >> x >> y;
    if (iss.fail())
        return;
}

void WorldController::handleEbo(std::istringstream &iss)
{
    std::string eggIdStr;

    iss >> eggIdStr;
    if (iss.fail())
        return;
}

void WorldController::handleEdi(std::istringstream &iss)
{
    std::string eggIdStr;

    iss >> eggIdStr;
    if (iss.fail())
        return;
}

void WorldController::handleSeg(std::istringstream &iss)
{
    iss >> _winner;
    if (iss.fail())
        _winner.clear();
}

void WorldController::handleSmg(std::istringstream &iss)
{
    std::getline(iss >> std::ws, _lastServerMessage);
}

void WorldController::handleSuc(std::istringstream &iss)
{
    (void)iss;
}

void WorldController::handleSbp(std::istringstream &iss)
{
    (void)iss;
}

void WorldController::handleSst(std::istringstream &iss)
{
    int value = 0;

    iss >> value;
    if (!iss.fail())
        _timeUnit = value;
}