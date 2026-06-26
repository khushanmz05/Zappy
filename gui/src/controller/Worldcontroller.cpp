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
    const std::map<std::string,
        void (WorldController::*)(std::istringstream &)> handlers = {
        {"msz", &WorldController::handleMsz},
        {"bct", &WorldController::handleBct},
        {"mct", &WorldController::handleMct},
        {"tna", &WorldController::handleTna},
        {"pic", &WorldController::handlePic},
        {"pie", &WorldController::handlePie},
        {"seg", &WorldController::handleSeg}
    };
    auto it = handlers.find(cmd);

    if (it != handlers.end())
        (this->*it->second)(iss);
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
    if (!iss.fail())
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
}

void WorldController::handleSeg(std::istringstream &iss)
{
    iss >> _winner;
}