//
// Created by alexl on 11/06/2026.
//

#ifndef PLAYERCONTROLLER_HPP
#define PLAYERCONTROLLER_HPP

#include <map>
#include <sstream>
#include <string>
#include <SFML/Graphics/Color.hpp>
#include "../model/Player.hpp"

class PlayerController
{
public:
    PlayerController() = default;

    void parseLine(const std::string &line);

    const std::map<int, Player> &getPlayers() const { return _players; }
    sf::Color getTeamColor(const std::string &team);

private:
    void handlePnw(std::istringstream &iss);
    void handlePpo(std::istringstream &iss);
    void handlePlv(std::istringstream &iss);
    void handlePin(std::istringstream &iss);
    void handlePgt(std::istringstream &iss);
    void handlePdr(std::istringstream &iss);
    void handlePdi(std::istringstream &iss);
    void handlePbc(std::istringstream &iss);
    void handlePex(std::istringstream &iss);
    void handlePfk(std::istringstream &iss);
    void handleJfk(std::istringstream &iss);
    void handleJee(std::istringstream &iss);

    std::map<int, Player> _players;
    std::map<std::string, sf::Color> _teamColors;

    static const sf::Color TEAM_PALETTE[];
};

#endif // PLAYERCONTROLLER_HPP
