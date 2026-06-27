//
// Created by alexl on 25/06/2026.
//

#ifndef WORLD_HPP
#define WORLD_HPP

#include <array>
#include <random>
#include <set>
#include <string>
#include <utility>
#include <vector>
#include "Egg.hpp"
#include "Resource.hpp"
#include "Team.hpp"
#include "Tile.hpp"

class World
{
public:
    World();

    void resize(int width, int height);
    void resetResources();
    int countResource(std::size_t resource) const;
    std::pair<int, int> addRandomResource(std::size_t resource,
                                          std::mt19937 &rng);
    std::vector<std::pair<int, int>> fillResources(
        const std::array<int, 7> &amounts, std::mt19937 &rng);
    std::vector<std::pair<int, int>> respawnResources(
        const std::array<int, 7> &targets, std::mt19937 &rng);
    void startIncantation(int x, int y);
    void stopIncantation(int x, int y);
    bool isIncanting(int x, int y) const;

    int getWidth() const { return _width; }
    int getHeight() const { return _height; }
    bool isInitialized() const { return _initialized; }

    Tile &getTile(int x, int y);
    const Tile &getTile(int x, int y) const;

    const std::vector<std::vector<Tile>> &getTiles() const;
    std::vector<std::vector<Tile>> &getTiles();

    void initializeResources();
    std::vector<std::pair<int, int>> respawnMissingResources();
    bool takeResource(int x, int y, int resource);
    void placeResource(int x, int y, int resource);
    bool hasResources(int x, int y,
        const std::array<int, Resource::COUNT> &resources) const;
    void consumeResources(int x, int y,
        const std::array<int, Resource::COUNT> &resources);

    
    void addTeam(const std::string &name);
    const std::vector<Team> &getTeams() const { return _teams; }

    std::vector<Egg> &getEggs() { return _eggs; }
    const std::vector<Egg> &getEggs() const { return _eggs; }

private:
    std::size_t index(int x, int y) const;
    int getResourceTarget(std::size_t resource) const;
    int countResource(std::size_t resource) const;
    std::pair<int, int> addRandomResource(std::size_t resource);

    std::set<std::pair<int, int>> _incantations;
    int _width = 0;
    int _height = 0;
    bool _initialized = false;
    std::vector<std::vector<Tile>> _tiles;
    std::vector<Egg> _eggs;
    std::vector<Team> _teams;
    std::mt19937 _rng;
};

#endif // WORLD_HPP
