#include "FoodManager.hpp"
#include "GuiBroadcaster.hpp"

#include <algorithm>
#include <chrono>

FoodManager::FoodManager(const Config &config, std::vector<Client> &clients)
    : _config(config), _clients(clients)
{
}

long long FoodManager::tickMilliseconds() const
{
    return std::max(1LL, 126000LL / _config.freq);
}

void FoodManager::start(Client &client) const
{
    client.startFoodTimer(std::chrono::steady_clock::now()
        + std::chrono::milliseconds(tickMilliseconds()));
}

void FoodManager::killPlayer(Client &client)
{
    int playerId = client.player().id;

    client.clearRunningCommand();
    client.output().append("dead\n");
    client.markForClose();
    GuiBroadcaster::send(_clients,
        "pdi #" + std::to_string(playerId) + "\n");
}

void FoodManager::consumeFood(Client &client)
{
    PlayerState &player = client.player();

    if (player.inventory[0] > 0)
        --player.inventory[0];
    if (player.inventory[0] <= 0) {
        killPlayer(client);
        return;
    }
    client.scheduleNextFoodTick(client.foodTickEnd()
        + std::chrono::milliseconds(tickMilliseconds()));
}

void FoodManager::update()
{
    for (auto &client : _clients) {
        if (!client.isAlive() || client.getType() != ClientType::Ai)
            continue;
        if (!client.hasPlayer() || client.shouldCloseAfterWrite())
            continue;
        while (client.foodTickFinished()
            && !client.shouldCloseAfterWrite())
            consumeFood(client);
    }
}

long long FoodManager::timeUntilUpdate() const
{
    long long timeout = -1;
    auto now = std::chrono::steady_clock::now();

    for (const auto &client : _clients) {
        if (!client.isAlive() || client.getType() != ClientType::Ai)
            continue;
        if (!client.hasPlayer() || client.shouldCloseAfterWrite())
            continue;
        long long remaining = std::chrono::duration_cast<
            std::chrono::milliseconds>(client.foodTickEnd() - now).count();
        if (remaining < 0)
            remaining = 0;
        if (timeout == -1 || remaining < timeout)
            timeout = remaining;
    }
    return timeout;
}
