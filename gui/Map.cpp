#include "Map.hpp"
#include <sstream>
#include <iostream>

void Map::init(int width, int height)
{
    _width  = width;
    _height = height;
    _tiles.assign(height, std::vector<Tile>(width));
}

void Map::parseLine(const std::string &line)
{
    std::cout << "received: [" << line << "]\n";
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    if (cmd == "bct") {
        int x, y, q0, q1, q2, q3, q4, q5, q6;
        iss >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6;
        if (iss.fail()) 
            return;
        if (x < 0 || x >= _width 
            || y < 0 || y >= _height) 
        return;
        Tile &t = _tiles[y][x];
        t.food = q0;
        t.linemate = q1;
        t.deraumere = q2;
        t.sibur = q3;
        t.mendiane  = q4;
        t.phiras = q5;
        t.thystame = q6;
    }
}