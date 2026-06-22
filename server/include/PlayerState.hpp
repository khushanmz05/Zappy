#pragma once

#include <array>
#include <string>

struct PlayerState {
    static constexpr std::size_t ResourceCount = 7;

    int id = -1;
    int x = 0;
    int y = 0;
    int orientation = 1;
    int level = 1;
    std::string team;
    std::array<int, ResourceCount> inventory = {};
};