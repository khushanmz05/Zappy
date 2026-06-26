#include "TeamMessage.hpp"
#include <sstream>

static std::string valueForKey(const std::string &token,
    const std::string &key)
{
    const std::string prefix = key + "=";

    if (token.rfind(prefix, 0) != 0)
        return "";
    return token.substr(prefix.size());
}

std::string makeStatusMessage(const std::string &team,
    const std::string &sender, int level, const std::string &objective)
{
    std::ostringstream stream;

    stream << "ZAPPY" << " team=" << team << " sender=" << sender
        << " type=status level=" << level << " objective=" << objective;
    return stream.str();
}

std::string makeIncantationRequestMessage(const std::string &team,
    const std::string &sender, int level, int requestId)
{
    std::ostringstream stream;

    stream << "ZAPPY" << " team=" << team << " sender=" << sender
        << " type=incantation_request level=" << level
        << " request=" << requestId;
    return stream.str();
}

std::string makeArrivedMessage(const std::string &team,
    const std::string &sender, int requestId)
{
    std::ostringstream stream;

    stream << "ZAPPY" << " team=" << team << " sender=" << sender
        << " type=arrived request=" << requestId;
    return stream.str();
}

bool parseTeamMessage(const std::string &rawMessage, TeamMessage &message)
{
    std::istringstream stream(rawMessage);
    std::string token;

    if (!(stream >> token) || token != "ZAPPY")
        return false;
    message = TeamMessage();
    while (stream >> token) {
        std::string value;

        value = valueForKey(token, "team");
        if (!value.empty())
            message.team = value;
        value = valueForKey(token, "sender");
        if (!value.empty())
            message.sender = value;
        value = valueForKey(token, "type");
        if (!value.empty())
            message.type = value;
        value = valueForKey(token, "objective");
        if (!value.empty())
            message.objective = value;
        value = valueForKey(token, "level");
        if (!value.empty())
            message.level = std::stoi(value);
        value = valueForKey(token, "request");
        if (!value.empty())
            message.requestId = std::stoi(value);
    }
    return !message.team.empty() && !message.sender.empty()
        && !message.type.empty();
}
