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

    if (cmd == "msz" || cmd == "bct" || cmd == "mct" || cmd == "tna"
        || cmd == "pic" || cmd == "pie" || cmd == "enw" || cmd == "ebo"
        || cmd == "edi" || cmd == "seg" || cmd == "smg" || cmd == "suc"
        || cmd == "sbp" || cmd == "sst") {
        _worldController.parseLine(line);
        } else if (cmd == "pnw" || cmd == "ppo" || cmd == "plv" || cmd == "pin"
            || cmd == "pbc" || cmd == "pdi" || cmd == "pex" || cmd == "pfk"
            || cmd == "jfk" || cmd == "jee") {
            _playerController.parseLine(line);
            }
}