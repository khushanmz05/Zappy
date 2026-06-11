#pragma once
#include "Player.hpp"
#include <map>
#include <string>
#include <vector>
#include <SFML/Graphics.hpp>

class PlayerManager {
public:
    PlayerManager() = default;
    void parseLine(const std::string &line);
    const std::map<int, Player> &getPlayers() const { return _players; }
    sf::Color getTeamColor(const std::string &team);

private:
    std::map<int, Player> _players;
    std::map<std::string, sf::Color> _teamColors;

    static const sf::Color TEAM_PALETTE[];

    void handlePnw(std::istringstream &iss);
    void handlePpo(std::istringstream &iss);
    void handlePlv(std::istringstream &iss);
    void handlePin(std::istringstream &iss);
};