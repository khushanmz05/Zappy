//
// Created by alexl on 15/06/2026.
//

#include "../../include/controller/GuiProtocolParser.hpp"

void GuiProtocolParser::parseLine(const std::string &line)
{
    _worldController.parseLine(line);
    _playerController.parseLine(line);
}