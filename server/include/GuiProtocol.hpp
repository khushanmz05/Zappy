#ifndef GUI_PROTOCOL_HPP
#define GUI_PROTOCOL_HPP

#pragma once

#include "Config.hpp"
#include "World.hpp"

#include <string>
#include <vector>

class GuiProtocol {
public:
    static std::string handleCommand(const Config &config, const World &world,
        const std::string &line);

private:
    static std::string makeMsz(const Config &config);
    static std::string makeBct(const World &world, int x, int y);
    static std::string makeMct(const World &world);
    static std::string makeTna(const Config &config);
    static std::string makeSgt(const Config &config);

    static bool parseBct(const Config &config, const std::string &line, int &x, int &y);
    static bool parsePlayerId(const std::string &line, const std::string &name, int &id);
    static bool isNumber(const std::string &str);
    static const PlayerState *findPlayer(const std::vector<PlayerState> &players, int id);

    static std::string makeBct(int x, int y);
    static std::string makePpo(const PlayerState &player);
    static std::string makePlv(const PlayerState &player);
    static std::string makePin(const PlayerState &player);
};

#endif //GUI_PROTOCOL_HPP