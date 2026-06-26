#pragma once

#include "AiProtocol.hpp"
#include <deque>
#include <string>

class AiClient {
public:
    struct BroadcastMessage {
        int direction = 0;
        std::string message;
    };

    explicit AiClient(const Args &args);
    ~AiClient();

    void connectAndHandshake();
    bool forward();
    bool right();
    bool left();
    std::string look();
    std::string inventory();
    bool take(const std::string &resource);
    bool set(const std::string &resource);
    bool incantation();
    bool broadcast(const std::string &message);
    int connectNbr();
    bool fork();

    static int foodAmountFromInventory(const std::string &inventoryResponse);
    bool isAlive() const;
    bool hasBroadcastMessage() const;
    BroadcastMessage popBroadcastMessage();
    int currentLevel() const;
    int availableSlots() const;
    int mapWidth() const;
    int mapHeight() const;

private:
    enum class ResponseType {
        Ok,
        Ko,
        Dead,
        Data,
        ElevationUnderway,
        CurrentLevel,
        Broadcast,
        Number,
        Unknown
    };

    Args _args;
    int _socket = -1;
    int _availableSlots = 0;
    int _mapWidth = 0;
    int _mapHeight = 0;
    int _level = 1;
    bool _alive = true;
    bool _elevationUnderway = false;
    std::string _receiveBuffer;
    std::deque<BroadcastMessage> _broadcastMessages;

    void connectToServer();
    void sendLine(const std::string &line);
    std::string readLine();
    bool isCurrentLevelResponse(const std::string &line) const;
    bool isNumberResponse(const std::string &line) const;
    bool parseBroadcastMessage(const std::string &line,
        BroadcastMessage &message) const;
    int levelFromResponse(const std::string &line) const;
    ResponseType parseResponse(const std::string &line) const;
    std::string readCommandResponse(ResponseType &type);
    ResponseType readRegularResponse();
};
