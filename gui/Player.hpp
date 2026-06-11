#pragma once
#include <string>

struct Player {
    int id;
    int x;
    int y;
    int orientation; 
    int level;
    std::string team;

    // inventory
    int food = 0;
    int linemate = 0;
    int deraumere = 0;
    int sibur = 0;
    int mendiane = 0;
    int phiras = 0;
    int thystame = 0;
};