//
// Created by alexl on 15/06/2026.
//

#include "../../include/controller/WorldController.hpp"

#include <sstream>

void WorldController::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;
    if (cmd == "msz") handleMsz(iss);
    else if (cmd == "bct") handleBct(iss);
    else if (cmd == "tna") handleTna(iss);
}

void WorldController::handleMsz(std::istringstream &iss)
{
    int w = 0;
    int h = 0;
    iss >> w >> h;
    if (!iss.fail()) _world.resize(w, h);
}

void WorldController::handleBct(std::istringstream &iss)
{
    int x = 0, y = 0;
    int q[7] = {0};

    iss >> x >> y >> q[0] >> q[1] >> q[2] >> q[3] >> q[4] >> q[5] >> q[6];
    if (iss.fail() || _world.getWidth() <= 0 || _world.getHeight() <= 0) return;

    Tile &t = _world.getTile(x, y);
    t.x = x;
    t.y = y;
    for (int i = 0; i < 7; ++i)
        t.resources[i] = q[i];
}

void WorldController::handleTna(std::istringstream &iss)
{
    (void)iss;
}