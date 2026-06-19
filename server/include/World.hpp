//
// Created by alexl on 15/06/2026.
//

#ifndef WORLD_HPP
#define WORLD_HPP

#include "Tile.hpp"
#include <vector>

class World {
public:
    void resize(int width, int height);

    int getWidth() const { return _width; }
    int getHeight() const { return _height; }

    Tile &getTile(int x, int y);
    const Tile &getTile(int x, int y) const;

private:
    int _width = 0;
    int _height = 0;
    std::vector<std::vector<Tile>> _tiles;
};

#endif // WORLD_HPP