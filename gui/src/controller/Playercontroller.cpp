#include "../../include/controller/PlayerController.hpp"

const sf::Color PlayerController::TEAM_PALETTE[] = {
    sf::Color(255, 100, 100),
    sf::Color(100, 180, 255),
    sf::Color(100, 220, 120),
    sf::Color(255, 200,  60),
    sf::Color(210, 120, 255),
    sf::Color(255, 140,  80),
    sf::Color( 80, 220, 220),
    sf::Color(255, 150, 200),
};

sf::Color PlayerController::getTeamColor(const std::string &team)
{
    std::map<std::string, sf::Color>::iterator it = _teamColors.find(team);
    if (it == _teamColors.end()) {
        const int idx = static_cast<int>(_teamColors.size() % (sizeof(TEAM_PALETTE) / sizeof(TEAM_PALETTE[0])));
        _teamColors[team] = TEAM_PALETTE[idx];
    }
    return _teamColors[team];
}

void PlayerController::parseLine(const std::string &line)
{
    std::istringstream iss(line);
    std::string cmd;
    iss >> cmd;

    static const std::map<std::string, void (PlayerController::*)(std::istringstream &)> handlers = {
        {"pnw", &PlayerController::handlePnw},
        {"ppo", &PlayerController::handlePpo},
        {"plv", &PlayerController::handlePlv},
        {"pin", &PlayerController::handlePin},
        {"pgt", &PlayerController::handlePgt},
        {"pdr", &PlayerController::handlePdr},
        {"pdi", &PlayerController::handlePdi},
        {"pbc", &PlayerController::handlePbc},
        {"pex", &PlayerController::handlePex},
        {"pfk", &PlayerController::handlePfk},
        {"jfk", &PlayerController::handleJfk},
        {"jee", &PlayerController::handleJee}
    };

    const auto it = handlers.find(cmd);
    if (it != handlers.end())
        (this->*it->second)(iss);
}

void PlayerController::handlePnw(std::istringstream &iss)
{
    std::string idStr;
    std::string team;
    int x = 0;
    int y = 0;
    int orientation = 1;
    int level = 1;

    iss >> idStr >> x >> y >> orientation >> level >> team;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    Player player;
    player.id = id;
    player.x = x;
    player.y = y;
    player.orientation = orientation;
    player.level = level;
    player.team = team;
    _players[id] = player;
    getTeamColor(team);
}

void PlayerController::handlePpo(std::istringstream &iss)
{
    std::string idStr;
    int x = 0;
    int y = 0;
    int orientation = 1;

    iss >> idStr >> x >> y >> orientation;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    it->second.x = x;
    it->second.y = y;
    it->second.orientation = orientation;
}

void PlayerController::handlePlv(std::istringstream &iss)
{
    std::string idStr;
    int level = 1;

    iss >> idStr >> level;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    it->second.level = level;
}

void PlayerController::handlePin(std::istringstream &iss)
{
    std::string idStr;
    int x = 0;
    int y = 0;
    std::array<int, 7> resources = {};

    iss >> idStr >> x >> y;
    for (int &r : resources)
        iss >> r;

    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    it->second.x = x;
    it->second.y = y;
    it->second.inventory = resources;
}

void PlayerController::handlePgt(std::istringstream &iss)
{
    std::string idStr;
    int resource = 0;

    iss >> idStr >> resource;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    if (resource >= 0 && resource < 7)
        it->second.inventory[resource]++;
}

void PlayerController::handlePdr(std::istringstream &iss)
{
    std::string idStr;
    int resource = 0;

    iss >> idStr >> resource;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    if (resource >= 0 && resource < 7 && it->second.inventory[resource] > 0)
        it->second.inventory[resource]--;
}

void PlayerController::handlePdi(std::istringstream &iss)
{
    std::string idStr;

    iss >> idStr;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    _players.erase(id);
}

void PlayerController::handlePbc(std::istringstream &iss) {
    std::string idStr;
    std::string message;

    iss >> idStr;
    std::getline(iss, message);
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

}

void PlayerController::handlePex(std::istringstream &iss) {
    std::string idStr;

    iss >> idStr;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    _players.erase(id);
}

void PlayerController::handlePfk(std::istringstream &iss) {
    std::string idStr;

    iss >> idStr;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    _players.erase(id);
}

void PlayerController::handleJfk(std::istringstream &iss)
{
    std::string idStr;

    iss >> idStr;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    it->second.skin = PlayerSkin::Jfk;
}

void PlayerController::handleJee(std::istringstream &iss)
{
    std::string idStr;

    iss >> idStr;
    if (iss.fail() || idStr.empty() || idStr[0] != '#')
        return;

    const int id = std::stoi(idStr.substr(1));
    std::map<int, Player>::iterator it = _players.find(id);
    if (it == _players.end())
        return;

    it->second.skin = PlayerSkin::Jee;
}