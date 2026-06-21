#ifndef SERVER_HPP
#define SERVER_HPP

#include "Client.hpp"
#include "Config.hpp"
#include "../include/World.hpp"

#include <poll.h>
#include <string>
#include <vector>
#include <algorithm>
#include <iostream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>
#include <array>
#include <chrono>
#include <cerrno>


struct ServerPlayer {
    int id;
    int x;
    int y;
    int orientation;
    int level;
    std::string team;
    int inventory[7];
};

class Server {
public:
    explicit Server(const Config &config);
    ~Server();

    void run();

private:
    Config _config;
    World _world;
    int _serverFd;
    int _nextPlayerId;
    std::vector<Client> _clients;
    std::vector<pollfd> _fds;

    void buildPollFds();
    void handlePollEvents();
    int getConnectedPlayers(const std::string &team) const;
    int getAvailableSlots(const std::string &team) const;
    
    void acceptClient();
    void readClient(std::size_t index);
    void writeClient(std::size_t index);
    void executeQueuedCommands();
    void executeCommand(Client &client, const Command &command);
    void processClientLines(Client &client);
    void handleLine(Client &client, const std::string &line);
    void handleAiCommand(Client &client, const std::string &line);
    void handleGuiCommand(Client &client, const std::string &line);
    void authenticateClient(Client &client, const std::string &line);
    void authenticateGui(Client &client);
    bool authenticateAi(Client &client, const std::string &line);
    void handleClientEvent(std::size_t pollIndex);
    std::vector<PlayerState> getPlayerStates() const;
    std::string executeInventory(const Client &client) const;
    std::string executeLook(const Client &client) const;
    std::string executeMove(Client &client, CommandType type);
    std::string executeTake(Client &client, const std::string &resource);
    std::string executeSet(Client &client, const std::string &resource);
    std::string executeConnectNbr(const Client &client) const;

    void closeClient(std::size_t index);
    void removeDeadClients();
    void updateAiCommands();
    void startNextCommand(Client &client);
    void finishCommand(Client &client);
    int getCommandDuration(CommandType type) const;
    int getPollTimeout() const;
    void updateFoodTimers();
    void consumePlayerFood(Client &client);
    void killPlayer(Client &client);
    void broadcastToGui(const std::string &message);
    long long getFoodTickMilliseconds() const;
};

#endif //SERVER_HPP