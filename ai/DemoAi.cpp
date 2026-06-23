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

std::string DemoAi::currentTile(const std::string &lookResponse) const
{
    std::size_t begin = lookResponse.find('[');
    std::size_t end = lookResponse.find(',', begin);

    if (begin == std::string::npos)
        return "";
    begin++;
    if (end == std::string::npos)
        end = lookResponse.find(']', begin);
    if (end == std::string::npos)
        return "";
    return lookResponse.substr(begin, end - begin);
}

bool DemoAi::tileHasResource(const std::string &tile,
    const std::string &resource) const
{
    std::istringstream stream(tile);
    std::string item;

    while (stream >> item) {
        if (item == resource)
            return true;
    }
    return false;
}

int DemoAi::resourceAmountFromInventory(const std::string &response,
    const std::string &resource) const
{
    std::string cleaned = response;
    std::istringstream stream;
    std::string item;
    int amount = 0;

    for (char &character : cleaned) {
        if (character == '[' || character == ']' || character == ',')
            character = ' ';
    }
    stream.str(cleaned);
    while (stream >> item >> amount) {
        if (item == resource)
            return amount < 0 ? 0 : amount;
    }
    return 0;
}

bool DemoAi::searchMove(int attempt)
{
    int width = _client.mapWidth();

    if (width < 2)
        width = 2;
    if (attempt % width == 0)
        return _client.right() && _client.forward() && _client.left();
    return _client.forward();
}

bool DemoAi::searchResource(const std::string &resource, int maxAttempts)
{
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        std::string look = _client.look();
        std::string tile = currentTile(look);

        std::cout << "Objective: Searching " << resource << " (attempt "
            << attempt << "/" << maxAttempts << ")" << std::endl;
        std::cout << "Look: " << look << std::endl;
        if (!_client.isAlive())
            return false;
        if (tileHasResource(tile, resource))
            return true;
        if (!searchMove(attempt))
            return false;
    }
    return false;
}

bool DemoAi::ensureFood()
{
    std::string inventory = _client.inventory();
    int food = resourceAmountFromInventory(inventory, "food");
    int attempts = _client.mapWidth() * _client.mapHeight() * 2;

    std::cout << "Inventory: " << inventory << std::endl;
    std::cout << "Food: " << food << std::endl;
    if (food >= 5)
        return true;
    if (!searchResource("food", attempts))
        return fail("food not found");
    if (!_client.take("food"))
        return fail("Take food failed");
    return true;
}

bool DemoAi::prepareLinemate()
{
    std::string inventory;
    int linemate = 0;

    if (!_client.take("linemate"))
        return fail("Take linemate failed");
    inventory = _client.inventory();
    std::cout << "Inventory: " << inventory << std::endl;
    linemate = resourceAmountFromInventory(inventory, "linemate");
    if (linemate <= 0)
        return fail("linemate missing from inventory");
    if (!_client.set("linemate"))
        return fail("Set linemate failed");
    return true;
}

bool DemoAi::run()
{
    try {
        int attempts = _client.mapWidth() * _client.mapHeight() * 2;

        std::cout << "Objective: Starting level 2 demo" << std::endl;
        if (!ensureFood())
            return false;
        if (!searchResource("linemate", attempts))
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
