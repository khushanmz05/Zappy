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

    bool hasVisibleFood(const std::string &lookResponse) const;
    std::string commandStatus(bool success) const;
    MoveCommand randomMove();
    void move(bool visibleFood);
};
