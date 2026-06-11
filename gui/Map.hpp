#pragma once
#include "Tile.hpp"
#include <vector>
#include <string>

class Map {
public:
    Map() = default;
    void init(int width, int height);
    void parseLine(const std::string &line);

    int getWidth()  const { return _width; }
    int getHeight() const { return _height; }
    const Tile &getTile(int x, int y) const { return _tiles[y][x]; }

private:
    int _width  = 0;
    int _height = 0;
    std::vector<std::vector<Tile>> _tiles;
};