#pragma once

#include "CommandType.hpp"

#include <string>

class Command {
public:
    Command();
    Command(CommandType type, const std::string &argument);

    CommandType getType() const;
    const std::string &getArgument() const;

    bool isValid() const;

private:
    CommandType _type;
    std::string _argument;
};