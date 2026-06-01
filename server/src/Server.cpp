#include "Server.hpp"
#include "Socket.hpp"

#include <iostream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

static std::string cleanLine(const std::string &line)
{
    if (!line.empty() && line.back() == '\r')
        return line.substr(0, line.size() - 1);
    return line;
}

Server::Server(const Config &config)
    : _config(config), _serverFd(-1)
{
    _serverFd = createServerSocket(_config.port);
}

Server::~Server()
{
    for (auto &client : _clients)
        client.closeFd();
    if (_serverFd != -1)
        close(_serverFd);
}

void Server::run()
{
    while (true) {
        buildPollFds();
        if (poll(_fds.data(), _fds.size(), -1) == -1)
            throw std::runtime_error("poll failed");
        handlePollEvents();
    }
}

void Server::buildPollFds()
{
    _fds.clear();
    _fds.push_back({_serverFd, POLLIN, 0});
    for (auto &client : _clients) {
        short events = POLLIN;

        if (!client.output().empty())
            events |= POLLOUT;
        _fds.push_back({client.getFd(), events, 0});
    }
}

void Server::handlePollEvents()
{
    if (_fds[0].revents & POLLIN)
        acceptClient();
    for (std::size_t i = 1; i < _fds.size(); ++i) {
        if (_fds[i].revents & POLLIN)
            readClient(i - 1);
        if (_fds[i].revents & POLLOUT)
            writeClient(i - 1);
    }
    removeDeadClients();
}

void Server::acceptClient()
{
    int fd = accept(_serverFd, nullptr, nullptr);

    if (fd == -1)
        return;
    if (setNonBlocking(fd) == -1) {
        close(fd);
        return;
    }
    _clients.emplace_back(fd);
    _clients.back().output() += "WELCOME\n";
    std::cout << "New client connected: " << fd << std::endl;
}

void Server::readClient(std::size_t index)
{
    char buffer[1024];
    ssize_t size = read(_clients[index].getFd(), buffer, sizeof(buffer) - 1);

    if (size <= 0) {
        closeClient(index);
        return;
    }
    buffer[size] = '\0';
    _clients[index].input() += buffer;
    processClientLines(_clients[index]);
}

void Server::writeClient(std::size_t index)
{
    Client &client = _clients[index];
    ssize_t size = write(client.getFd(), client.output().c_str(),
        client.output().size());

    if (size <= 0) {
        closeClient(index);
        return;
    }
    client.output().erase(0, size);
}

void Server::processClientLines(Client &client)
{
    std::size_t pos = client.input().find('\n');

    while (pos != std::string::npos) {
        std::string line = client.input().substr(0, pos);

        client.input().erase(0, pos + 1);
        handleLine(client, cleanLine(line));
        pos = client.input().find('\n');
    }
}

void Server::handleLine(Client &client, const std::string &line)
{
    if (!client.isAuthenticated()) {
        authenticateClient(client, line);
        return;
    }
    client.output() += "ko\n";
}

void Server::authenticateClient(Client &client, const std::string &line)
{
    if (line == "GRAPHIC") {
        client.setType(ClientType::Gui);
        client.setAuthenticated(true);
        client.output() += "msz " + std::to_string(_config.width);
        client.output() += " " + std::to_string(_config.height) + "\n";
        return;
    }
    for (const auto &team : _config.teams) {
        if (line == team) {
            client.setType(ClientType::Ai);
            client.setAuthenticated(true);
            client.output() += std::to_string(_config.clientsNb) + "\n";
            client.output() += std::to_string(_config.width);
            client.output() += " " + std::to_string(_config.height) + "\n";
            return;
        }
    }
    client.output() += "ko\n";
}

void Server::closeClient(std::size_t index)
{
    _clients[index].closeFd();
}

void Server::removeDeadClients()
{
    std::vector<Client> alive;

    for (auto &client : _clients) {
        if (client.isAlive())
            alive.push_back(std::move(client));
    }
    _clients = std::move(alive);
}