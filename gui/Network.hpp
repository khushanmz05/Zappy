#pragma once
#include <SFML/Network.hpp>
#include <string>
#include <vector>
#include <functional>

class Network {
public:
    Network(const std::string &host, int port);
    ~Network() = default;

    void send(const std::string &msg);
    void receive(std::function<void(const std::string &)> onLine);
    void drainInitialData(std::function<void(const std::string &)> onLine);
    void handshake();
    int getMapWidth()  const { return _mapWidth; }
    int getMapHeight() const { return _mapHeight; }

private:
    sf::TcpSocket _socket;
    std::string _buf;
    int _mapWidth  = 0;
    int _mapHeight = 0;
};