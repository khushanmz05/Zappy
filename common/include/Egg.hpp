//
// Created by alexl on 11/06/2026.
//

#ifndef EGG_HPP
#define EGG_HPP

#include <string>

struct Egg {
    int id = -1;
    std::string team;
    int x = 0;
    int y = 0;
    bool alive = true;
};

#endif // EGG_HPP