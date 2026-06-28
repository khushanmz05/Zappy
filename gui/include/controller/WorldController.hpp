//
// Created by alexl on 11/06/2026.
//

#ifndef WORLDCONTROLLER_HPP
#define WORLDCONTROLLER_HPP

#include <sstream>
#include <string>

#include "../../../common/include/World.hpp"

class WorldController {
public:
    explicit WorldController(World &world) : _world(world) {}

    void parseLine(const std::string &line);

private:
    void handleMsz(std::istringstream &iss);
    void handleBct(std::istringstream &iss);
    void handleMct(std::istringstream &iss);
    void handleTna(std::istringstream &iss);
    void handlePic(std::istringstream &iss);
    void handlePie(std::istringstream &iss);
    void handleEnw(std::istringstream &iss);
    void handleEbo(std::istringstream &iss);
    void handleEdi(std::istringstream &iss);
    void handleSeg(std::istringstream &iss);
    void handleSmg(std::istringstream &iss);
    void handleSuc(std::istringstream &iss);
    void handleSbp(std::istringstream &iss);
    void handleSst(std::istringstream &iss);

    int _timeUnit = 100;
    World &_world;
    std::string _winner;
    std::string _lastServerMessage;
};

#endif // WORLDCONTROLLER_HPP