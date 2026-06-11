#include "CommandParser.hpp"
#include <unordered_map>

static bool startsWith(const std::string &line, const std::string &prefix)
{
    return line.rfind(prefix, 0) == 0;
}

bool CommandParser::isValidResource(const std::string &resource)
{
    return resource == "food"
        || resource == "linemate"
        || resource == "deraumere"
        || resource == "sibur"
        || resource == "mendiane"
        || resource == "phiras"
        || resource == "thystame";
}

Command CommandParser::parseTake(const std::string &line)
{
    std::string resource;

    if (!startsWith(line, "Take "))
        return Command();
    resource = line.substr(5);
    if (!isValidResource(resource))
        return Command();
    return Command(CommandType::Take, resource);
}

Command CommandParser::parseSet(const std::string &line)
{
    std::string resource;

    if (!startsWith(line, "Set "))
        return Command();
    resource = line.substr(4);
    if (!isValidResource(resource))
        return Command();
    return Command(CommandType::Set, resource);
}

Command CommandParser::parseBroadcast(const std::string &line)
{
    std::string message;

    if (!startsWith(line, "Broadcast "))
        return Command();
    message = line.substr(10);
    if (message.empty())
        return Command();
    return Command(CommandType::Broadcast, message);
}

Command CommandParser::parseAiCommand(const std::string &line)
{
    static const std::unordered_map<std::string, CommandType> commands = {
        {"Forward", CommandType::Forward},
        {"Right", CommandType::Right},
        {"Left", CommandType::Left},
        {"Look", CommandType::Look},
        {"Inventory", CommandType::Inventory},
        {"Connect_nbr", CommandType::ConnectNbr},
        {"Fork", CommandType::Fork},
        {"Eject", CommandType::Eject},
        {"Incantation", CommandType::Incantation}
    };

    auto it = commands.find(line);

    if (it != commands.end())
        return Command(it->second, "");
    if (startsWith(line, "Take "))
        return parseTake(line);
    if (startsWith(line, "Set "))
        return parseSet(line);
    if (startsWith(line, "Broadcast "))
        return parseBroadcast(line);
    return Command();
}