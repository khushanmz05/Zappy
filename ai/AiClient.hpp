#pragma once

#include "AiProtocol.hpp"
#include <string>

class AiClient {
public:
    explicit AiClient(const Args &args);
    ~AiClient();

    void connectAndHandshake();
    bool forward();
    bool right();
    bool left();
    std::string look();
    std::string inventory();

    int availableSlots() const;
    int mapWidth() const;
    int mapHeight() const;

private:
    Args _args;
    int _socket = -1;
    int _availableSlots = 0;
    int _mapWidth = 0;
    int _mapHeight = 0;

    void connectToServer();
    void sendLine(const std::string &line);
    std::string readLine();
};
