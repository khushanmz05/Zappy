#include "CommandQueue.hpp"

bool CommandQueue::push(const Command &command)
{
    if (!command.isValid())
        return false;
    if (full())
        return false;
    _commands.push_back(command);
    return true;
}

Command CommandQueue::pop()
{
    Command command;

    if (_commands.empty())
        return command;
    command = _commands.front();
    _commands.pop_front();
    return command;
}

bool CommandQueue::empty() const
{
    return _commands.empty();
}

bool CommandQueue::full() const
{
    return _commands.size() >= MAX_SIZE;
}

std::size_t CommandQueue::size() const
{
    return _commands.size();
}

const Command &CommandQueue::front() const
{
    return _commands.front();
}

void CommandQueue::clear()
{
    _commands.clear();
}