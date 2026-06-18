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

bool SurvivalAi::hasVisibleFood(const std::string &lookResponse) const
{
    if (lookResponse.find("food") != std::string::npos)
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
            std::string inventory = _client.inventory();
            std::string look;
            bool visibleFood = false;

            if (!_client.isAlive())
                return;
            std::cout << "Inventory: " << inventory << std::endl;
            std::cout << "Food: " << AiClient::foodAmountFromInventory(inventory) << std::endl;
            look = _client.look();
            if (!_client.isAlive())
                return;
            visibleFood = hasVisibleFood(look);
            std::cout << "Look: " << look << std::endl;
            std::cout << "Visible food: " << (visibleFood ? "yes" : "no") << std::endl;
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
