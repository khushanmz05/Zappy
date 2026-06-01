#include "Config.hpp"
#include "Server.hpp"

#include <exception>
#include <iostream>

int main(int ac, char **av)
{
    try {
        Config config = Config::parse(ac, av);

        config.validate();
        Server server(config);
        server.run();
    } catch (const std::exception &error) {
        std::cerr << "zappy_server: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}