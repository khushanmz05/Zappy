#include "AiClient.hpp"
#include "AiProtocol.hpp"

#include <chrono>
#include <exception>
#include <iostream>
#include <string>
#include <thread>

static bool hasVisibleFood(const std::string &lookResponse)
{
    return lookResponse.find("food") != std::string::npos;
}

static void runSurvivalLoop(AiClient &client)
{
    while (client.isAlive()) {
        std::string inventory = client.inventory();
        std::string look;

        if (!client.isAlive())
            return;
        std::cout << "Inventory: " << inventory << std::endl;
        std::cout << "Food: "
            << AiClient::foodAmountFromInventory(inventory) << std::endl;
        look = client.look();
        if (!client.isAlive())
            return;
        std::cout << "Look: " << look << std::endl;
        std::cout << "Visible food: "
            << (hasVisibleFood(look) ? "yes" : "no") << std::endl;
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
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
        runSurvivalLoop(client);
    } catch (const std::exception &error) {
        std::cerr << "zappy_ai: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}
