#include "Config.hpp"
#include "Server.hpp"

#include <exception>
#include <iostream>
#include <csignal>

int main(int ac, char **av)
{
    try {
        std::signal(SIGPIPE, SIG_IGN);
        Config config = Config::parse(ac, av);
        Server server(config);

        server.run();
    } catch (const std::exception &error) {
        std::cerr << "zappy_server: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}