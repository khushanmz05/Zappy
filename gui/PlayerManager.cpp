#include "PlayerManager.hpp"
#include <sstream>

const sf::Color PlayerManager::TEAM_PALETTE[] = {
    sf::Color(255, 100, 100),  // red
    sf::Color(100, 180, 255),  // blue
    sf::Color(100, 220, 120),  // green
    sf::Color(255, 200,  60),  // yellow
    sf::Color(210, 120, 255),  // purple
    sf::Color(255, 140,  80),  // orange
    sf::Color( 80, 220, 220),  // cyan
    sf::Color(255, 150, 200),  // pink
};

sf::Color PlayerManager::getTeamColor(const std::string &team)
{
    if (_teamColors.find(team) == _teamColors.end()) {
        int idx = _teamColors.size() % (sizeof(TEAM_PALETTE) / sizeof(TEAM_PALETTE[0]));
        _teamColors[team] = TEAM_PALETTE[idx];
    }
    return _teamColors[team];
}

void PlayerManager::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    if (cmd == "pnw") handlePnw(iss);
    else if (cmd == "ppo") handlePpo(iss);
    else if (cmd == "plv") handlePlv(iss);
    else if (cmd == "pin") handlePin(iss);
}

void PlayerManager::handlePnw(std::istringstream &iss)
{
    // pnw #n X Y O L N
    std::string idStr, team;
    int x, y, o, l;
    iss >> idStr >> x >> y >> o >> l >> team;
    if (iss.fail()) 
        return;

    int id = std::stoi(idStr.substr(1));
    Player p;
    p.id = id;
    p.x  = x;
    p.y = y;
    p.orientation = o;
    p.level = l;
    p.team  = team;
    _players[id]  = p;
    getTeamColor(team); // register color
}

void PlayerManager::handlePpo(std::istringstream &iss)
{
    // ppo #n X Y O
    std::string idStr;
    int x, y, o;
    iss >> idStr >> x >> y >> o;
    if (iss.fail()) 
        return;

    int id = std::stoi(idStr.substr(1));
    if (_players.find(id) == _players.end()) 
        return;
    _players[id].x = x;
    _players[id].y = y;
    _players[id].orientation = o;
}

void PlayerManager::handlePlv(std::istringstream &iss)
{
    // plv #n L
    std::string idStr;
    int level;
    iss >> idStr >> level;
    if (iss.fail()) 
        return;

    int id = std::stoi(idStr.substr(1));
    if (_players.find(id) == _players.end()) 
        return;
    _players[id].level = level;
}

void PlayerManager::handlePin(std::istringstream &iss)
{
    // pin #n X Y q0 q1 q2 q3 q4 q5 q6
    std::string idStr;
    int x, y, q0, q1, q2, q3, q4, q5, q6;
    iss >> idStr >> x >> y >> q0 >> q1 >> q2 >> q3 >> q4 >> q5 >> q6;
    if (iss.fail()) 
        return;

    int id = std::stoi(idStr.substr(1));
    if (_players.find(id) == _players.end()) 
        return;
    Player &p = _players[id];
    p.food = q0;
    p.linemate = q1;
    p.deraumere = q2;
    p.sibur = q3;
    p.mendiane = q4;
    p.phiras = q5;
    p.thystame = q6;
}