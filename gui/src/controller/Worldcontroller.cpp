//
// Created by alexl on 15/06/2026.
//

#include "../../include/controller/WorldController.hpp"
#include <functional>

void WorldController::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    const std::map<std::string, void(WorldController::*)(std::istringstream &)> handlers = {
        {"msz", &WorldController::handleMsz},
        {"bct", &WorldController::handleBct},
        {"mct", &WorldController::handleMct},
        {"tna", &WorldController::handleTna},
        {"pic", &WorldController::handlePic},
        {"pie", &WorldController::handlePie},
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
    if (iss.fail()) {
        return;
    }
    _world.resize(width, height);
}

void WorldController::handleBct(std::istringstream &iss)
{
    int x = 0;
    int y = 0;
    int q0 = 0;
    int q1 = 0;
    int q2 = 0;
    int q3 = 0;
    int q4 = 0;
    int q5 = 0;
    int q6 = 0;

    iss >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6;
    if (iss.fail() || !_world.isInitialized()) {
        return;
    }

    Tile &tile = _world.getTile(x, y);
    tile.resources[0] = q0;
    tile.resources[1] = q1;
    tile.resources[2] = q2;
    tile.resources[3] = q3;
    tile.resources[4] = q4;
    tile.resources[5] = q5;
    tile.resources[6] = q6;
}

void WorldController::handleMct(std::istringstream &iss)
{
    (void)iss;
}

void WorldController::handleTna(std::istringstream &iss)
{
    std::string teamName;
    iss >> teamName;
    if (iss.fail()) {
        return;
    }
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