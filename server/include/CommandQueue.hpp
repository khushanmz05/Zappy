#pragma once

#include "Command.hpp"

#include <cstddef>
#include <deque>

class CommandQueue {
public:
    static const std::size_t MAX_SIZE = 10;

    bool push(const Command &command);
    Command pop();

    bool empty() const;
    bool full() const;
    std::size_t size() const;

    const Command &front() const;
    void clear();

private:
    std::deque<Command> _commands;
};