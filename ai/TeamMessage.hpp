#pragma once

#include <string>

struct TeamMessage {
    std::string team;
    std::string sender;
    std::string type;
    std::string objective;
    int level = 0;
    int requestId = 0;
};

std::string makeStatusMessage(const std::string &team,
    const std::string &sender, int level, const std::string &objective);
std::string makeIncantationRequestMessage(const std::string &team,
    const std::string &sender, int level, int requestId);
std::string makeArrivedMessage(const std::string &team,
    const std::string &sender, int requestId);
bool parseTeamMessage(const std::string &rawMessage, TeamMessage &message);
