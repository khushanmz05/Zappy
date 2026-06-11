#include "AiClient.hpp"
#include "AiProtocol.hpp"

#include <exception>
#include <iostream>
#include <string>

static std::string commandStatus(const AiClient &client, bool success)
{
    if (!client.isAlive())
        return "dead";
    return success ? "ok" : "ko";
}

int main(int ac, char **av)
{
    try {
        Args args = parseArgs(ac, av);
        AiClient client(args);

        client.connectAndHandshake();
        std::cout << "Connected to " << args.name << ": "
            << client.availableSlots() << " slot(s), map "
            << client.mapWidth() << "x" << client.mapHeight() << std::endl;
        std::cout << "Forward: " << commandStatus(client, client.forward())
            << std::endl;
        if (!client.isAlive())
            return 0;
        std::cout << "Right: " << commandStatus(client, client.right())
            << std::endl;
        if (!client.isAlive())
            return 0;
        std::cout << "Left: " << commandStatus(client, client.left())
            << std::endl;
        if (!client.isAlive())
            return 0;
        std::cout << "Look: " << client.look() << std::endl;
        std::cout << "Inventory: " << client.inventory() << std::endl;
    } catch (const std::exception &error) {
        std::cerr << "zappy_ai: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}
