#pragma once

#include "Command.hpp"

#include <string>

class CommandParser {
public:
    static Command parseAiCommand(const std::string &line);

private:
    static bool isValidResource(const std::string &resource);
    static Command parseTake(const std::string &line);
    static Command parseSet(const std::string &line);
    static Command parseBroadcast(const std::string &line);
};