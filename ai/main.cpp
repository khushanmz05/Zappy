#include "AiClient.hpp"
#include "AiProtocol.hpp"
#include "DemoAi.hpp"

#include <exception>
#include <iostream>

int main(int ac, char **av)
{
    try {
        Args args = parseArgs(ac, av);
        AiClient client(args);
        DemoAi ai(client);

        client.connectAndHandshake();
        std::cout << "Connected to " << args.name << ": "
            << client.availableSlots() << " slot(s), map "
            << client.mapWidth() << "x" << client.mapHeight() << std::endl;
        if (!ai.run())
            return 84;
    } catch (const std::exception &error) {
        std::cerr << "zappy_ai: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}
