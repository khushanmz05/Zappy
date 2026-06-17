#pragma once

#include "Config.hpp"
#include "PlayerState.hpp"

#include <string>
#include <vector>

class GuiProtocol {
public:
    static std::string handleCommand(const Config &config, const std::string &line);
    static std::string handleCommand(const Config &config, const std::vector<PlayerState> &players, const std::string &line);

private:
    enum class CommandType {
        Msz,
        Bct,
        Mct,
        Tna,
        Sgt,
        Ppo,
        Plv,
        Pin,
        Unknown
    };

    static CommandType getCommandType(const std::string &line);
    static std::string getCommandName(const std::string &line);

    static std::string handleMsz(const Config &config);
    static std::string handleBct(const Config &config, const std::string &line);
    static std::string handleMct(const Config &config);
    static std::string handleTna(const Config &config);
    static std::string handleSgt(const Config &config);
    static std::string handlePpo(const std::vector<PlayerState> &players, const std::string &line);
    static std::string handlePlv(const std::vector<PlayerState> &players, const std::string &line);
    static std::string handlePin(const std::vector<PlayerState> &players, const std::string &line);

    static bool parseBct(const Config &config, const std::string &line, int &x, int &y);
    static bool parsePlayerId(const std::string &line, const std::string &name, int &id);
    static bool isNumber(const std::string &str);
    static const PlayerState *findPlayer(const std::vector<PlayerState> &players, int id);

    static std::string makeBct(int x, int y);
    static std::string makePpo(const PlayerState &player);
    static std::string makePlv(const PlayerState &player);
    static std::string makePin(const PlayerState &player);
};