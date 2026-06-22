#include "DemoAi.hpp"

#include <iostream>
#include <sstream>

DemoAi::DemoAi(AiClient &client)
    : _client(client)
{
}

bool DemoAi::fail(const std::string &message) const
{
    if (!_client.isAlive())
        std::cout << "Objective failed: AI is dead" << std::endl;
    else
        std::cout << "Objective failed: " << message << std::endl;
    return false;
}

bool DemoAi::hasVisibleResource(const std::string &lookResponse,
    const std::string &resource) const
{
    if (lookResponse.find(resource) != std::string::npos)
        return true;
    return false;
}

int DemoAi::resourceAmountFromInventory(const std::string &inventoryResponse,
    const std::string &resource) const
{
    std::string cleaned = inventoryResponse;
    std::istringstream stream;
    std::string currentResource;
    int amount = 0;

    for (char &character : cleaned) {
        if (character == '[' || character == ']' || character == ',')
            character = ' ';
    }
    stream.str(cleaned);
    while (stream >> currentResource) {
        if (!(stream >> amount))
            return 0;
        if (currentResource == resource) {
            if (amount < 0)
                return 0;
            return amount;
        }
    }
    return 0;
}

bool DemoAi::searchResource(const std::string &resource, int maxAttempts)
{
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        std::string look;
        bool visibleResource = false;

        std::cout << "Objective: Searching " << resource << " (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        look = _client.look();
        if (!_client.isAlive())
            return false;
        std::cout << "Look: " << look << std::endl;
        visibleResource = hasVisibleResource(look, resource);
        if (visibleResource)
            return true;
        if (attempt % 2 == 1) {
            if (!_client.right())
                std::cout << "Search turn rejected" << std::endl;
        } else {
            if (!_client.forward())
                std::cout << "Search move rejected" << std::endl;
        }
        if (!_client.isAlive())
            return false;
    }
    return false;
}

bool DemoAi::ensureFood(int food)
{
    const int enoughFood = 5;

    if (food >= enoughFood)
        return true;
    std::cout << "Objective: Food is low, searching food" << std::endl;
    if (!searchResource("food", 10))
        return fail("food not found");
    std::cout << "Objective: Taking food" << std::endl;
    if (!_client.take("food"))
        return fail("Take food failed");
    return true;
}

bool DemoAi::prepareLinemate()
{
    std::string inventory;
    int linemate = 0;

    std::cout << "Objective: Taking linemate" << std::endl;
    if (!_client.take("linemate"))
        return fail("Take linemate failed");
    inventory = _client.inventory();
    if (!_client.isAlive())
        return false;
    std::cout << "Inventory: " << inventory << std::endl;
    linemate = resourceAmountFromInventory(inventory, "linemate");
    if (linemate <= 0)
        return fail("linemate missing from inventory");
    std::cout << "Objective: Setting linemate" << std::endl;
    if (!_client.set("linemate"))
        return fail("Set linemate failed");
    return true;
}

bool DemoAi::run()
{
    try {
        std::string inventory;
        std::string look;
        int food = 0;

        std::cout << "Objective: Starting level 2 demo" << std::endl;
        inventory = _client.inventory();
        if (!_client.isAlive())
            return false;
        food = resourceAmountFromInventory(inventory, "food");
        std::cout << "Inventory: " << inventory << std::endl;
        std::cout << "Food: " << food << std::endl;
        if (!ensureFood(food))
            return false;
        look = _client.look();
        if (!_client.isAlive())
            return false;
        std::cout << "Look: " << look << std::endl;
        if (!hasVisibleResource(look, "linemate")
            && !searchResource("linemate", 10))
            return fail("linemate not found");
        if (!prepareLinemate())
            return false;
        std::cout << "Objective: Starting incantation" << std::endl;
        if (!_client.incantation())
            return fail("incantation rejected by server");
        std::cout << "Success: level " << _client.currentLevel()
            << " demo completed" << std::endl;
        return true;
    } catch (const std::exception &error) {
        return fail(error.what());
    }
}
