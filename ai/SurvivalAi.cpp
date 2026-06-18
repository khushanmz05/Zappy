#include "SurvivalAi.hpp"
#include <chrono>
#include <exception>
#include <iostream>
#include <thread>

SurvivalAi::SurvivalAi(AiClient &client)
    : _client(client)
{
    std::random_device randomDevice;

    _generator.seed(randomDevice());
}

bool SurvivalAi::hasVisibleResource(const std::string &lookResponse,
    const std::string &resource) const
{
    if (lookResponse.find(resource) != std::string::npos)
        return true;
    return false;
}

std::string SurvivalAi::commandStatus(bool success) const
{
    if (!_client.isAlive())
        return "dead";
    if (success)
        return "ok";
    return "ko";
}

void SurvivalAi::printVisibleResource(int resourceType, bool visible) const
{
    switch (resourceType)
    {
    case 1:
        std::cout << "Visible food: ";
        break;
    case 2:
        std::cout << "Visible linemate: ";
        break;
    default:
        std::cout << "Undefined resource: ";
        break;
    }   

    if (visible)
        std::cout << "yes" << std::endl;
    else
        std::cout << "no" << std::endl;
}

bool SurvivalAi::inspectSurroundings()
{
    std::string inventory = _client.inventory();
    std::string look;
    bool visibleFood = false;
    bool visibleLinemate = false;

    if (!_client.isAlive())
        return false;
    std::cout << "Inventory: " << inventory << std::endl;
    std::cout << "Food: "
        << AiClient::foodAmountFromInventory(inventory) << std::endl;
    look = _client.look();
    if (!_client.isAlive())
        return false;
    visibleFood = hasVisibleResource(look, "food");
    visibleLinemate = hasVisibleResource(look, "linemate");
    std::cout << "Look: " << look << std::endl;
    printVisibleResource(1, visibleFood);
    std::cout << "Objective: Searching linemate" << std::endl;
    printVisibleResource(2, visibleLinemate);
    return visibleFood;
}

<<<<<<< HEAD
=======
bool SurvivalAi::searchLinemate(int maxAttempts)
{
    for (int attempt = 1; attempt <= maxAttempts; attempt++) {
        std::string look;
        bool visibleLinemate = false;

        std::cout << "Objective: Searching linemate (attempt " << attempt
            << "/" << maxAttempts << ")" << std::endl;
        look = _client.look();
        if (!_client.isAlive())
            return false;
        visibleLinemate = hasVisibleResource(look, "linemate");
        std::cout << "Look: " << look << std::endl;
        printVisibleResource(2, visibleLinemate);
        if (visibleLinemate)
            return true;
        if (attempt < maxAttempts)
            searchStep(attempt);
    }
    return false;
}

void SurvivalAi::searchStep(int attempt)
{
    bool success = false;

    if (attempt % 2 == 1) {
        success = _client.right();
        std::cout << "Search Right: " << commandStatus(success) << std::endl;
    } else {
        success = _client.forward();
        std::cout << "Search Forward: " << commandStatus(success)
            << std::endl;
    }
}

void SurvivalAi::moveTowardLinemate()
{
    bool success = false;

    std::cout << "Objective: Moving toward linemate" << std::endl;
    success = _client.forward();
    std::cout << "Linemate Forward: " << commandStatus(success) << std::endl;
}

>>>>>>> b2db94b (ADD: search and move toward linemate)
SurvivalAi::MoveCommand SurvivalAi::randomMove()
{
    std::uniform_int_distribution<int> distribution(0, 2);
    int choice = distribution(_generator);

    if (choice == 0)
        return MoveCommand::Forward;
    if (choice == 1)
        return MoveCommand::Left;
    return MoveCommand::Right;
}

void SurvivalAi::move(bool visibleFood)
{
    MoveCommand command = visibleFood ? MoveCommand::Forward : randomMove();
    bool success = false;

    if (command == MoveCommand::Forward) {
        success = _client.forward();
        std::cout << "Forward: " << commandStatus(success) << std::endl;
    } else if (command == MoveCommand::Left) {
        success = _client.left();
        std::cout << "Left: " << commandStatus(success) << std::endl;
    } else {
        success = _client.right();
        std::cout << "Right: " << commandStatus(success) << std::endl;
    }
}

void SurvivalAi::run()
{
    while (_client.isAlive()) {
        try {
            bool visibleFood = inspectSurroundings();

            if (!_client.isAlive())
                return;
<<<<<<< HEAD
=======
            if (!searchLinemate(5)) {
                std::cout << "Objective failed: linemate not found" << std::endl;
                return;
            }
            moveTowardLinemate();
            if (!_client.isAlive())
                return;
>>>>>>> b2db94b (ADD: search and move toward linemate)
            move(visibleFood);
        } catch (const std::exception &error) {
            if (!_client.isAlive()) {
                std::cerr << "zappy_ai: stopping AI: " << error.what() << std::endl;
                return;
            }
            std::cerr << "zappy_ai: ignored unexpected response: "
                << error.what() << std::endl;
        }
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}
