//
// Created by alexl on 28/06/2026.
//

#ifndef GUIEVENTS_HPP
#define GUIEVENTS_HPP

#include "Config.hpp"
#include "PlayerState.hpp"
#include "../../common/include/World.hpp"

#include <string>
#include <vector>

class GuiEvents {
public:
    static std::string msz(const Config &config);
    static std::string bct(const World &world, int x, int y);
    static std::string mct(const World &world);
    static std::string tna(const std::string &teamName);

    static std::string pnw(const PlayerState &player);
    static std::string ppo(const PlayerState &player);
    static std::string plv(const PlayerState &player);
    static std::string pin(const PlayerState &player);

    static std::string pgt(const PlayerState &player, int resource);
    static std::string pdr(const PlayerState &player, int resource);
    static std::string pbc(const PlayerState &player, const std::string &message);
    static std::string pic(int x, int y, int level,
        const std::vector<int> &playerIds);
    static std::string pie(int x, int y, bool success);
    static std::string pdi(const PlayerState &player);
    static std::string pex(const PlayerState &player);
    static std::string pfk(const PlayerState &player);

    static std::string enw(int eggId, int playerId, int x, int y);
    static std::string ebo(int eggId);
    static std::string edi(int eggId);

    static std::string seg(const std::string &teamName);
    static std::string smg(const std::string &message);
    static std::string suc();
    static std::string sbp();
};

#endif //GUIEVENTS_HPP
