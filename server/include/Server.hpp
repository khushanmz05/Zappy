#ifndef SERVER_HPP
#define SERVER_HPP

#include "AiCommandExecutor.hpp"
#include "Client.hpp"
#include "Config.hpp"
#include "FoodManager.hpp"
#include "GameRules.hpp"
#include "ResourceManager.hpp"
#include "World.hpp"

#include <poll.h>
#include <chrono>
#include <string>
#include <vector>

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
    AiCommandExecutor _commandExecutor;
    ResourceManager _resourceManager;
    FoodManager _foodManager;
    bool _gameEnded;
    std::string _winningTeam;
    std::chrono::steady_clock::time_point _gameEndTime;

    void buildPollFds();
    void handlePollEvents();
    void handleClientEvent(std::size_t pollIndex);
    void acceptClient();
    void readClient(std::size_t index);
    void writeClient(std::size_t index);
    void closeClient(std::size_t index);
    void removeDeadClients();

    void processClientLines(Client &client);
    void handleLine(Client &client, const std::string &line);
    void handleAiCommand(Client &client, const std::string &line);
    void handleGuiCommand(Client &client, const std::string &line);
    void authenticateClient(Client &client, const std::string &line);
    void authenticateGui(Client &client);
    bool authenticateAi(Client &client, const std::string &line);
    int getConnectedPlayers(const std::string &team) const;
    int getAliveEggs(const std::string &team) const;
    Egg *claimEgg(const std::string &team);
    int getAvailableSlots(const std::string &team) const;
    int countTeamPlayersAtLevel(const std::string &team, int level) const;
    std::string findWinningTeam() const;
    void checkVictoryCondition();
    void endGame(const std::string &team);
    bool victoryDelayExpired() const;
    void closeClientsAfterVictoryDelay();

    void updateAiCommands();
    void startNextCommand(Client &client);
    void finishCommand(Client &client);
    int getCommandDuration(CommandType type) const;
    int getPollTimeout() const;
    int getVictoryPollTimeout() const;
};

#endif
