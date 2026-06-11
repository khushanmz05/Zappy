#include "Network.hpp"
#include <stdexcept>
#include <iostream>
#include <sstream>

Network::Network(const std::string &host, int port)
{
    if (_socket.connect(host, port) != sf::Socket::Done)
        throw std::runtime_error("Cannot connect to " + host + ":" + std::to_string(port));

    _socket.setBlocking(true);
    handshake();
    _socket.setBlocking(false);
}

void Network::handshake()
{
    char buf[128] = {};
    std::size_t received = 0;

    _socket.receive(buf, sizeof(buf), received);
    if (std::string(buf, received).find("WELCOME") == std::string::npos)
        throw std::runtime_error("Expected WELCOME");

    send("GRAPHIC\n");

    char buf2[128] = {};
    _socket.receive(buf2, sizeof(buf2), received);
    std::istringstream iss(std::string(buf2, received));
    std::string cmd;
    iss >> cmd >> _mapWidth >> _mapHeight;
    if (cmd != "msz" || iss.fail())
        throw std::runtime_error("Expected msz");

    // capture initial server burst into _buf
    char init[65536] = {};
    _socket.setBlocking(false);
    _socket.receive(init, sizeof(init), received);
    if (received > 0)
        _buf += std::string(init, received);

}

void Network::send(const std::string &msg)
{
    _socket.send(msg.c_str(), msg.size());
}

void Network::receive(std::function<void(const std::string &)> onLine)
{
    std::string buf(4096, '\0');
    std::size_t received = 0;
    sf::Socket::Status status = _socket.receive(&buf[0], buf.size(), received);


    if (status != sf::Socket::Done && status != sf::Socket::NotReady)
        return;

    _buf += buf.substr(0, received);

    std::size_t pos;
    while ((pos = _buf.find('\n')) != std::string::npos) {
        std::string line = _buf.substr(0, pos);
        _buf.erase(0, pos + 1);
        if (!line.empty())
            onLine(line);
    }
}

void Network::drainInitialData(std::function<void(const std::string &)> onLine)
{
    std::size_t pos;
    while ((pos = _buf.find('\n')) != std::string::npos) {
        std::string line = _buf.substr(0, pos);
        _buf.erase(0, pos + 1);
        if (!line.empty())
            onLine(line);
    }
}