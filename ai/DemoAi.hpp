#pragma once

#include "AiClient.hpp"

#include <string>

class DemoAi {
public:
    explicit DemoAi(AiClient &client);

    bool run();

private:
    AiClient &_client;

    bool fail(const std::string &message) const;
    std::string currentTile(const std::string &lookResponse) const;
    bool tileHasResource(const std::string &tile,
        const std::string &resource) const;
    int resourceAmountFromInventory(const std::string &inventoryResponse,
        const std::string &resource) const;
    bool searchResource(const std::string &resource, int maxAttempts);
    bool searchMove(int attempt);
    bool ensureFood();
    bool prepareLinemate();
};
