#include "Client.hpp"

#include <unistd.h>

Client::Client(int clientFd)
    : _fd(clientFd), _authenticated(false), _type(ClientType::Unknown),
    _hasPlayer(false), _hasRunningCommand(false),
    _closeAfterWrite(false), _frozen(false)
{
}

int Client::getFd() const
{
    return _fd;
}

void Client::closeFd()
{
    if (_fd != -1)
        close(_fd);
    _fd = -1;
}

bool Client::isAlive() const
{
    return _fd != -1;
}

bool Client::isAuthenticated() const
{
    return _authenticated;
}

void Client::setAuthenticated(bool value)
{
    _authenticated = value;
}

ClientType Client::getType() const
{
    return _type;
}

void Client::setType(ClientType type)
{
    _type = type;
}

Buffer &Client::input()
{
    return _input;
}

Buffer &Client::output()
{
    return _output;
}

CommandQueue &Client::commands()
{
    return _commands;
}

bool Client::hasPlayer() const
{
    return _hasPlayer;
}

PlayerState &Client::player()
{
    return _player;
}

const PlayerState &Client::player() const
{
    return _player;
}

void Client::createPlayer(int id, const std::string &team, int width, int height)
{
    _hasPlayer = true;
    _player.id = id;
    _player.team = team;
    _player.x = width == 0 ? 0 : (id - 1) % width;
    _player.y = height == 0 ? 0 : (id - 1) % height;
    _player.orientation = ((id - 1) % 4) + 1;
    _player.level = 1;
    _player.inventory.fill(0);
    _player.inventory[0] = 10;
}

bool Client::hasRunningCommand() const
{
    return _hasRunningCommand;
}

const Command &Client::runningCommand() const
{
    return _runningCommand;
}

void Client::startCommand(const Command &command,
    std::chrono::steady_clock::time_point endTime)
{
    _runningCommand = command;
    _commandEnd = endTime;
    _hasRunningCommand = true;
}

bool Client::commandFinished() const
{
    return _hasRunningCommand
        && std::chrono::steady_clock::now() >= _commandEnd;
}

void Client::clearRunningCommand()
{
    _hasRunningCommand = false;
}

std::chrono::steady_clock::time_point Client::commandEnd() const
{
    return _commandEnd;
}

void Client::startFoodTimer(
    std::chrono::steady_clock::time_point nextFoodTime)
{
    _nextFoodTick = nextFoodTime;
}

bool Client::foodTickFinished() const
{
    return std::chrono::steady_clock::now() >= _nextFoodTick;
}

void Client::scheduleNextFoodTick(
    std::chrono::steady_clock::time_point nextFoodTime)
{
    _nextFoodTick = nextFoodTime;
}

std::chrono::steady_clock::time_point Client::foodTickEnd() const
{
    return _nextFoodTick;
}

void Client::markForClose()
{
    _closeAfterWrite = true;
}

bool Client::shouldCloseAfterWrite() const
{
    return _closeAfterWrite;
}

bool Client::isFrozen() const
{
    return _frozen;
}

void Client::setFrozen(bool frozen)
{
    _frozen = frozen;
}
