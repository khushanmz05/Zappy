#include "Config.hpp"

#include <stdexcept>

static bool isOption(const std::string &arg)
{
    return !arg.empty() && arg[0] == '-';
}

Config Config::parse(int ac, char **av)
{
    Config config;

    for (int i = 1; i < ac; ++i) {
        std::string arg = av[i];

        if (arg == "-p" && i + 1 < ac)
            config.port = std::stoi(av[++i]);
        else if (arg == "-x" && i + 1 < ac)
            config.width = std::stoi(av[++i]);
        else if (arg == "-y" && i + 1 < ac)
            config.height = std::stoi(av[++i]);
        else if (arg == "-c" && i + 1 < ac)
            config.clientsNb = std::stoi(av[++i]);
        else if (arg == "-f" && i + 1 < ac)
            config.freq = std::stoi(av[++i]);
        else if (arg == "-n") {
            while (i + 1 < ac && !isOption(av[i + 1]))
                config.teams.push_back(av[++i]);
        }
    }
    return config;
}

void Config::validate() const
{
    if (port <= 0 || width <= 0 || height <= 0)
        throw std::runtime_error("invalid map or port argument");
    if (clientsNb <= 0 || freq <= 0)
        throw std::runtime_error("invalid clients number or frequency");
    if (teams.empty())
        throw std::runtime_error("no team provided");
}