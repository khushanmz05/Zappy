#ifndef GUI_PROTOCOL_HPP
#define GUI_PROTOCOL_HPP

#include "Config.hpp"
#include "PlayerState.hpp"
#include "World.hpp"
#include "Client.hpp"

#include <string>
#include <vector>

class GuiProtocol {
public:
    static std::string handleCommand(Config &config, const World &world,
                                     std::vector<PlayerState> &players, const std::string &line);

private:
    enum class CommandType {
        Msz,
        Bct,
        Mct,
        Tna,
        Sgt,
        Sst,
        Ppo,
        Plv,
        Pin,
        Jfk,
        Jee,
        Unknown
    };

    static CommandType getCommandType(const std::string &commandName);
    static std::string getCommandName(const std::string &line);

    static std::string handleMsz(const Config &config);
    static std::string handleBct(const Config &config, const World &world,
        const std::string &line);
    static std::string handleMct(const World &world);
    static std::string handleTna(const Config &config);
    static std::string handleSgt(const Config &config);
    static std::string handlePpo(const std::vector<PlayerState> &players,
        const std::string &line);
    static std::string handlePlv(const std::vector<PlayerState> &players,
        const std::string &line);
    static std::string handlePin(const std::vector<PlayerState> &players,
        const std::string &line);
    static std::string handleSst(Config &config, const std::string &line);
    static std::string handleJfk(std::vector<PlayerState> &players,
        const std::string &line);
    static std::string handleJee(std::vector<PlayerState> &players,
        const std::string &line);

    static bool parseBct(const Config &config, const std::string &line,
        int &x, int &y);
    static bool parsePlayerId(const std::string &line,
        const std::string &name, int &id);
    static bool parseSst(const std::string &line, int &freq);
    static bool isNumber(const std::string &str);
    static const PlayerState *findPlayer(
        const std::vector<PlayerState> &players, int id);

    static std::string makeMsz(const Config &config);
    static std::string makeBct(const World &world, int x, int y);
    static std::string makeMct(const World &world);
    static std::string makeTna(const Config &config);
    static std::string makeSgt(const Config &config);
    static std::string makePpo(const PlayerState &player);
    static std::string makePlv(const PlayerState &player);
    static std::string makePin(const PlayerState &player);
    static std::string makeSuc();
    static std::string makeSbp();;
    static std::string makeSst(int freq);
};

#endif