#include <cstdlib>
#include <iostream>
#include <string>
#include "../include/core/game.hpp"

static void usage(const char *bin)
{
    std::cerr << "USAGE: " << bin << " -p port -h machine\n"
              << "  -p port     port number\n"
              << "  -h machine  hostname of the server\n";
}

int main(int argc, char **argv)
{
    int port = -1;
    std::string host = "localhost";

    for (int i = 1; i < argc; ++i) {
        const std::string arg(argv[i]);
        if (arg == "--help") {
            usage(argv[0]);
            return 0;
        }
        if (arg == "-p" && i + 1 < argc) {
            port = std::atoi(argv[++i]);
        } else if (arg == "-h" && i + 1 < argc) {
            host = argv[++i];
        } else {
            std::cerr << "Error: invalid argument " << arg << "\n";
            usage(argv[0]);
            return 84;
        }
    }

    if (port <= 0) {
        std::cerr << "Error: missing or invalid -p port\n";
        usage(argv[0]);
        return 84;
    }

    try {
        Game game(port, host);
        game.run();
    } catch (const std::exception &e) {
        std::cerr << "Fatal: " << e.what() << "\n";
        return 84;
    }
    return 0;
}