//
// Created by alexl on 11/06/2026.
//

#ifndef WORLD_HPP
#define WORLD_HPP

#include "tile.hpp"
#include "player.hpp"
#include "egg.hpp"
#include <vector>
#include <unordered_map>

class World {
public:
    World() = default;

    void resize(int width, int height);

    int getWidth() const { return _width; }
    int getHeight() const { return _height; }
    bool isInitialized() const { return _initialized; }

    Tile &getTile(int x, int y);
    const Tile &getTile(int x, int y) const;

    std::vector<Player> &getPlayers() { return _players; }
    const std::vector<Player> &getPlayers() const { return _players; }

    std::vector<Egg> &getEggs() { return _eggs; }
    const std::vector<Egg> &getEggs() const { return _eggs; }

    void addTeam(const std::string &team);
    const std::vector<std::string> &getTeams() const { return _teams; }

private:
    int _width = 0;
    int _height = 0;
    bool _initialized = false;
    std::vector<std::vector<Tile>> _tiles;
    std::vector<Player> _players;
    std::vector<Egg> _eggs;
    std::vector<std::string> _teams;

    std::size_t index(int x, int y) const { return y * _width + x; }
};

#endif //WORLD_HPP
