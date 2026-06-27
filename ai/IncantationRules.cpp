#include "IncantationRules.hpp"

static const std::array<std::string, 7> RESOURCE_NAMES = {
    "food", "linemate", "deraumere", "sibur",
    "mendiane", "phiras", "thystame"
};

static const int MAX_INCANTATION_LEVEL = 7;

static const std::array<std::array<int, 7>, 8> LEVEL_RESOURCES = {{
    {0, 0, 0, 0, 0, 0, 0},
    {0, 1, 0, 0, 0, 0, 0},
    {0, 1, 1, 1, 0, 0, 0},
    {0, 2, 0, 1, 0, 2, 0},
    {0, 1, 1, 2, 0, 1, 0},
    {0, 1, 2, 1, 3, 0, 0},
    {0, 1, 2, 3, 0, 1, 0},
    {0, 2, 2, 2, 2, 2, 1}
}};

static const std::array<int, 8> REQUIRED_PLAYERS = {
    0, 1, 2, 2, 4, 4, 6, 6
};

const std::array<std::string, 7> &resourceNames()
{
    return RESOURCE_NAMES;
}

int maxIncantationLevel()
{
    return MAX_INCANTATION_LEVEL;
}

int requiredResourceAmountForLevel(int level, const std::string &resource)
{
    if (level < 1 || level > MAX_INCANTATION_LEVEL)
        return 0;
    for (std::size_t index = 0; index < RESOURCE_NAMES.size(); index++) {
        if (RESOURCE_NAMES[index] == resource)
            return LEVEL_RESOURCES[level][index];
    }
    return 0;
}

int requiredPlayerCountForLevel(int level)
{
    if (level < 1 || level > MAX_INCANTATION_LEVEL)
        return 0;
    return REQUIRED_PLAYERS[level];
}
