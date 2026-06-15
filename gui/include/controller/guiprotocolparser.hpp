//
// Created by alexl on 11/06/2026.
//

#ifndef GUIPROTOCOLPARSER_HPP
#define GUIPROTOCOLPARSER_HPP

#include <string>
#include "playerController.hpp"
#include "WorldController.hpp"

class GuiProtocolParser {
public:
    GuiProtocolParser(WorldController &worldController, PlayerController &playerController)
        : _worldController(worldController), _playerController(playerController) {}

    void parseLine(const std::string &line);

private:
    WorldController &_worldController;
    PlayerController &_playerController;
};

#endif //GUIPROTOCOLPARSER_HPP
