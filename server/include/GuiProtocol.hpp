#pragma once

#include "Config.hpp"

#include <string>

class GuiProtocol {
public:
    static std::string handleCommand(const Config &config,
        const std::string &line);

private:
    static std::string makeMsz(const Config &config);
    static std::string makeBct(const Config &config, int x, int y);
    static std::string makeMct(const Config &config);
    static std::string makeTna(const Config &config);
    static std::string makeSgt(const Config &config);

    static bool parseBct(const Config &config, const std::string &line,
        int &x, int &y);
};