#include "AiProtocol.hpp"
#include <iostream>

Args parseArgs(int ac, char **av)
{
    Args args;

    for (int i = 1; i < ac; i++) {
        std::string flag = av[i];

        if (flag == "-p" && i + 1 < ac) {
            args.port = std::stoi(av[++i]);
        } else if (flag == "-n" && i + 1 < ac) {
            args.name = av[++i];
        } else if (flag == "-h" && i + 1 < ac) {
            args.host = av[++i];
        } else {
            throw std::runtime_error("Invalid arguments");
        }
    }
    if (args.port <= 0 || args.name.empty())
        throw std::runtime_error("Usage: ./zappy_ai -p port -n name -h machine");
    return args;
}
