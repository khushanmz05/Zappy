#pragma once

#include "Buffer.hpp"
#include "ClientType.hpp"
#include "CommandQueue.hpp"

class Client {
public:
    explicit Client(int clientFd);

    int getFd() const;
    void closeFd();

    bool isAlive() const;
    bool isAuthenticated() const;
    void setAuthenticated(bool value);

    ClientType getType() const;
    void setType(ClientType type);

    Buffer &input();
    Buffer &output();
    CommandQueue &commands();

private:
    int _fd;
    bool _authenticated;
    ClientType _type;
    Buffer _input;
    Buffer _output;
    CommandQueue _commands;
};