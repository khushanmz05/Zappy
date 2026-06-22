//
// Created by alexl on 15/06/2026.
//

#include "../../include/controller/GuiProtocolParser.hpp"

#include <sstream>

void GuiProtocolParser::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;
    if (cmd == "msz" || cmd == "bct" || cmd == "mct" || cmd == "tna")
        _worldController.parseLine(line);
    else if (cmd == "pnw" || cmd == "ppo" || cmd == "plv"
        || cmd == "pin" || cmd == "pgt" || cmd == "pdr")
        _playerController.parseLine(line);
}