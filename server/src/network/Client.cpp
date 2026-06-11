#include "Client.hpp"

#include <unistd.h>

Client::Client(int clientFd)
    : _fd(clientFd), _authenticated(false), _type(ClientType::Unknown)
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