//
// Created by alexl on 11/06/2026.
//

#ifndef PLAYER_HPP
#define PLAYER_HPP

#include <array>
#include <string>

enum class PlayerSkin {
    Default,
    Jfk,
    Jee
};

struct Player {
    int id = 0;
    int x = 0;
    int y = 0;
    int orientation = 0;
    int level = 1;
    std::string team;

    std::array<int, 7> inventory{};
    PlayerSkin skin = PlayerSkin::Default;
};

#endif // PLAYER_HPP