#include "Command.hpp"

Command::Command()
    : _type(CommandType::Invalid), _argument("")
{
}

Command::Command(CommandType type, const std::string &argument)
    : _type(type), _argument(argument)
{
}

CommandType Command::getType() const
{
    return _type;
}

const std::string &Command::getArgument() const
{
    return _argument;
}

bool Command::isValid() const
{
    return _type != CommandType::Invalid;
}