#include <cstdlib>
#include <iostream>
#include <string>
#include <getopt.h>
#include "../include/core/Game.hpp"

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


    static const struct option long_options[] = {
        {"port", required_argument, nullptr, 'p'},
        {"host", required_argument, nullptr, 'h'},
        {"help", no_argument, nullptr, '0'},
        {nullptr, 0, nullptr, 0}
    };

    int opt = 0;
    while ((opt = getopt_long(argc, argv, "p:h:", long_options, nullptr)) != -1) {
        switch (opt)
        {
        case 'p':
            port = std::atoi(optarg);
            break;
        case 'h':
            host = optarg;
            break;
        default:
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