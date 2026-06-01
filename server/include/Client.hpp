#pragma once

#include "ClientType.hpp"

#include <string>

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

    std::string &input();
    std::string &output();

private:
    int _fd;
    bool _authenticated;
    ClientType _type;
    std::string _input;
    std::string _output;
};