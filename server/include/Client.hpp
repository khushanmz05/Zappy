#pragma once

#include "Buffer.hpp"
#include "ClientType.hpp"
#include "CommandQueue.hpp"
#include "PlayerState.hpp"

#include <chrono>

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
    bool hasRunningCommand() const;
    const Command &runningCommand() const;
    void startCommand(const Command &command,
        std::chrono::steady_clock::time_point endTime);
    bool commandFinished() const;
    void clearRunningCommand();
    std::chrono::steady_clock::time_point commandEnd() const;
    void startFoodTimer(std::chrono::steady_clock::time_point nextFoodTime);
    bool foodTickFinished() const;
    void scheduleNextFoodTick(
        std::chrono::steady_clock::time_point nextFoodTime);
    std::chrono::steady_clock::time_point foodTickEnd() const;
    void markForClose();
    bool shouldCloseAfterWrite() const;
    bool isFrozen() const;
    void setFrozen(bool frozen);

private:
    int _fd;
    bool _authenticated;
    ClientType _type;
    Buffer _input;
    Buffer _output;
    CommandQueue _commands;
    bool _hasPlayer;
    PlayerState _player;
    bool _hasRunningCommand;
    Command _runningCommand;
    std::chrono::steady_clock::time_point _commandEnd;
    std::chrono::steady_clock::time_point _nextFoodTick;
    bool _closeAfterWrite;
    bool _frozen;
};