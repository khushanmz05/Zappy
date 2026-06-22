//
// Created by alexl on 11/06/2026.
//

#ifndef NETWORKCLIENT_HPP
#define NETWORKCLIENT_HPP

#include <functional>
#include <string>
#include <SFML/Network/TcpSocket.hpp>

class NetworkClient {
public:
    NetworkClient(const std::string &host, int port);
    ~NetworkClient() = default;

    void send(const std::string &msg);
    void receive(const std::function<void(const std::string &)> &onLine);
    void drainInitialData(const std::function<void(const std::string &)> &onLine);
    bool isConnected() const { return _connected; }

private:
    void handshake();
    bool _connected = true;
    
    sf::TcpSocket _socket;
    std::string _buffer;
};

#endif //NETWORKCLIENT_HPP
