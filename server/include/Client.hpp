#pragma once

#include "Buffer.hpp"
#include "ClientType.hpp"
#include "CommandQueue.hpp"
#include "PlayerState.hpp"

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

    bool hasPlayer() const;
    PlayerState &player();
    const PlayerState &player() const;
    void createPlayer(int id, const std::string &team, int width, int height);

private:
    int _fd;
    bool _authenticated;
    ClientType _type;
    Buffer _input;
    Buffer _output;
    CommandQueue _commands;
    bool _hasPlayer;
    PlayerState _player;
};