#include "AiLog.hpp"
#include "AiClient.hpp"
#include "AiProtocol.hpp"
#include "DemoAi.hpp"

#include <cstdlib>
#include <exception>
#include <iostream>
#include <unistd.h>

int main(int ac, char **av)
{
    try {
        Args args = parseArgs(ac, av);
        AiClient client(args);
        int processId = static_cast<int>(getpid());
        std::string sender = "ai-" + std::to_string(processId);
        bool isFollower = std::getenv("ZAPPY_AI_TEAMMATE") != nullptr;
        bool canSpawnTeammates = !isFollower
            && std::getenv("ZAPPY_AI_AUTOSPAWN") != nullptr;
        DemoAi ai(client, args, av[0], sender, processId,
            isFollower, canSpawnTeammates);

        client.connectAndHandshake();
        aiDebugLog() << "Connected to " << args.name << ": "
            << client.availableSlots() << " slot(s), map "
            << client.mapWidth() << "x" << client.mapHeight() << std::endl;
        if (!ai.run())
            return 84;
    } catch (const std::exception &error) {
        aiDebugLog() << "zappy_ai: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}
