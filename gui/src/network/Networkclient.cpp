#include "../../include/network/NetworkClient.hpp"

#include <stdexcept>
#include <string>
#include <SFML/Network/IpAddress.hpp>
#include <iostream>

NetworkClient::NetworkClient(const std::string &host, int port)
    : _host(host), _port(port), _connected(false)
{
}

void NetworkClient::connect()
{
    if (_socket.connect(sf::IpAddress(_host), static_cast<unsigned short>(_port)) != sf::Socket::Done)
        throw std::runtime_error("Cannot connect to " + _host + ":" + std::to_string(_port));
    _socket.setBlocking(true);
    handshake();
    _socket.setBlocking(false);
    _connected = true;
}

void NetworkClient::handshake()
{
    char buffer[256] = {};
    std::size_t received = 0;

    if (_socket.receive(buffer, sizeof(buffer), received) != sf::Socket::Done) {
        throw std::runtime_error("Failed to receive WELCOME");
    }
    if (std::string(buffer, received).find("WELCOME") == std::string::npos) {
        throw std::runtime_error("Expected WELCOME");
    }

    send("GRAPHIC\n");

    char init[65536] = {};
    if (_socket.receive(init, sizeof(init), received) == sf::Socket::Done && received > 0) {
        _buffer += std::string(init, received);
    }
}

void NetworkClient::send(const std::string &msg)
{
    _socket.send(msg.c_str(), msg.size());
}

void NetworkClient::receive(const std::function<void(const std::string &)> &onLine)
{
     if (!_connected)
        return;

    std::string temp(4096, '\0');
    std::size_t received = 0;
    const sf::Socket::Status status = _socket.receive(&temp[0], temp.size(), received);

    if (status == sf::Socket::Disconnected || status == sf::Socket::Error) {
    std::cout << "disconnected: status=" << status << "\n";
    _connected = false;
    return;
}
    if (status != sf::Socket::Done && status != sf::Socket::NotReady) {
        return;
    }
    _buffer += temp.substr(0, received);

    std::size_t pos = 0;
    while ((pos = _buffer.find('\n')) != std::string::npos) {
        std::string line = _buffer.substr(0, pos);
        _buffer.erase(0, pos + 1);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            onLine(line);
        }
    }
}

void NetworkClient::drainInitialData(const std::function<void(const std::string &)> &onLine)
{
    std::size_t pos = 0;
    while ((pos = _buffer.find('\n')) != std::string::npos) {
        std::string line = _buffer.substr(0, pos);
        _buffer.erase(0, pos + 1);
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (!line.empty()) {
            onLine(line);
        }
    }
}