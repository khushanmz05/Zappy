#pragma once

#include "AiClient.hpp"
#include <random>
#include <string>

class SurvivalAi {
public:
    explicit SurvivalAi(AiClient &client);

    void run();

private:
    enum class MoveCommand {
        Forward,
        Left,
        Right
    };

    AiClient &_client;
    std::mt19937 _generator;

    bool hasVisibleResource(const std::string &lookResponse,
        const std::string &resource) const;
    std::string commandStatus(bool success) const;
    void printVisibleResource(int resourceType, bool visible) const;
    bool inspectSurroundings();
    bool searchLinemate(int maxAttempts);
    void searchStep(int attempt);
    void moveTowardLinemate();
    MoveCommand randomMove();
    void move(bool visibleFood);
};
