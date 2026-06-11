#pragma once

#include "Client.hpp"
#include "Config.hpp"

#include <poll.h>
#include <string>
#include <vector>

class Server {
public:
    explicit Server(const Config &config);
    ~Server();

    void run();

private:
    Config _config;
    int _serverFd;
    std::vector<Client> _clients;
    std::vector<pollfd> _fds;

    void buildPollFds();
    void handlePollEvents();

    void acceptClient();
    void readClient(std::size_t index);
    void writeClient(std::size_t index);

    void processClientLines(Client &client);
    void handleLine(Client &client, const std::string &line);
    void handleAiCommand(Client &client, const std::string &line);
    void handleGuiCommand(Client &client, const std::string &line);
    void authenticateClient(Client &client, const std::string &line);
    void authenticateGui(Client &client);
    bool authenticateAi(Client &client, const std::string &line);

    void closeClient(std::size_t index);
    void removeDeadClients();
};