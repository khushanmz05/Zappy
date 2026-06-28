#include "Server.hpp"
#include "CommandParser.hpp"
#include "GuiBroadcaster.hpp"
#include "GuiProtocol.hpp"
#include "GuiEvents.hpp"
#include "Socket.hpp"

#include <algorithm>
#include <cerrno>
#include <chrono>
#include <iostream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

static std::string cleanLine(const std::string &line)
{
    std::size_t end = line.find_last_not_of(" \t\r");

    if (end == std::string::npos)
        return "";
    return line.substr(0, end + 1);
}

Server::Server(const Config &config)
    : _config(config), _serverFd(-1), _nextPlayerId(1),
    _commandExecutor(_config, _world, _clients),
    _resourceManager(_config, _world, _clients),
    _foodManager(_config, _clients), _gameEnded(false)
{
    _world.resize(_config.width, _config.height);
    _resourceManager.initialize();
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
        if (!_gameEnded) {
            updateAiCommands();
            if (!_gameEnded) {
                _resourceManager.update();
                _foodManager.update();
            }
        }
        buildPollFds();
        if (poll(_fds.data(), _fds.size(), getPollTimeout()) == -1) {
            if (errno == EINTR)
                continue;
            throw std::runtime_error("poll failed");
        }
        handlePollEvents();
        if (_gameEnded)
            closeClientsAfterVictoryDelay();
        if (_gameEnded && _clients.empty())
            return;
        if (!_gameEnded) {
            updateAiCommands();
            if (!_gameEnded) {
                _resourceManager.update();
                _foodManager.update();
            }
        }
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

void Server::handleClientEvent(std::size_t pollIndex)
{
    std::size_t clientIndex = pollIndex - 1;
    short events = _fds[pollIndex].revents;

    if (events & (POLLERR | POLLHUP | POLLNVAL)) {
        closeClient(clientIndex);
        return;
    }
    if (events & POLLIN)
        readClient(clientIndex);
    if (!_clients[clientIndex].isAlive())
        return;
    if (events & POLLOUT)
        writeClient(clientIndex);
}

void Server::handlePollEvents()
{
    if (_fds[0].revents & POLLIN)
        acceptClient();
    for (std::size_t i = 1; i < _fds.size(); ++i)
        handleClientEvent(i);
    removeDeadClients();
}

void Server::acceptClient()
{
    int fd = accept(_serverFd, nullptr, nullptr);

    if (fd == -1) {
        if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
            return;
        std::cerr << "accept failed\n";
        return;
    }
    if (setNonBlocking(fd) == -1) {
        close(fd);
        return;
    }
    _clients.emplace_back(fd);
    _clients.back().output().append("WELCOME\n");
    if (_gameEnded) {
        _clients.back().output().append(GuiEvents::seg(_winningTeam));
        if (victoryDelayExpired())
            _clients.back().markForClose();
    }
}

void Server::readClient(std::size_t index)
{
    char buffer[1024];
    ssize_t size = read(_clients[index].getFd(), buffer, sizeof(buffer));

    if (size > 0) {
        _clients[index].input().append(
            buffer, static_cast<std::size_t>(size));
        processClientLines(_clients[index]);
        return;
    }
    if (size == 0) {
        closeClient(index);
        return;
    }
    if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
        return;
    closeClient(index);
}

void Server::writeClient(std::size_t index)
{
    Client &client = _clients[index];
    ssize_t size = write(client.getFd(), client.output().data().c_str(),
        client.output().size());

    if (size > 0) {
        client.output().consume(static_cast<std::size_t>(size));
        if (client.output().empty() && client.shouldCloseAfterWrite())
            closeClient(index);
        return;
    }
    if (size == -1
        && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR))
        return;
    closeClient(index);
}

void Server::closeClient(std::size_t index)
{
    if (_clients[index].hasPlayer())
        _commandExecutor.cancelIncantationsForPlayer(
            _clients[index].player().id);
    _clients[index].closeFd();
}

void Server::removeDeadClients()
{
    _clients.erase(
        std::remove_if(_clients.begin(), _clients.end(),
            [](const Client &client) {
                return !client.isAlive();
            }),
        _clients.end());
}

void Server::processClientLines(Client &client)
{
    while (client.input().hasLine()) {
        std::string line = cleanLine(client.input().popLine());

        handleLine(client, line);
    }
}

void Server::handleLine(Client &client, const std::string &line)
{
    if (_gameEnded) {
        client.output().append(GuiEvents::seg(_winningTeam));
        if (victoryDelayExpired())
            client.markForClose();
        return;
    }
    if (!client.isAuthenticated()) {
        authenticateClient(client, line);
        return;
    }
    if (client.getType() == ClientType::Ai) {
        handleAiCommand(client, line);
        return;
    }
    if (client.getType() == ClientType::Gui) {
        handleGuiCommand(client, line);
        return;
    }
    client.output().append("ko\n");
}

void Server::handleAiCommand(Client &client, const std::string &line)
{
    Command command = CommandParser::parseAiCommand(line);

    if (!command.isValid() || !client.commands().push(command))
        client.output().append("ko\n");
}

void Server::handleGuiCommand(Client &client, const std::string &line)
{
    client.output().append(GuiProtocol::handleCommand(_config, _world,
        GuiBroadcaster::getPlayers(_clients), line));
}

void Server::authenticateClient(Client &client, const std::string &line)
{
    if (line == "GRAPHIC") {
        authenticateGui(client);
        return;
    }
    if (!authenticateAi(client, line))
        client.output().append("ko\n");
}

void Server::authenticateGui(Client &client)
{
    client.setType(ClientType::Gui);
    client.setAuthenticated(true);
    client.output().append("msz " + std::to_string(_config.width) + " "
        + std::to_string(_config.height) + "\n");
    client.output().append(GuiProtocol::handleCommand(_config, _world,
        GuiBroadcaster::getPlayers(_clients), "mct"));
    for (const auto &team : _config.teams)
        client.output().append("tna " + team + "\n");
    for (const auto &player : GuiBroadcaster::getPlayers(_clients)) {
        client.output().append(GuiBroadcaster::makePnw(player));
        client.output().append(GuiBroadcaster::makePin(player));
    }
}

bool Server::authenticateAi(Client &client, const std::string &line)
{
    for (const auto &team : _config.teams) {
        if (line != team)
            continue;
        if (getAvailableSlots(team) <= 0) {
            client.output().append("ko\n");
            return true;
        }
        Egg *egg = nullptr;
        int baseSlots = _config.clientsNb - getConnectedPlayers(team);

        if (baseSlots <= 0)
            egg = claimEgg(team);
        client.setType(ClientType::Ai);
        client.setAuthenticated(true);
        client.createPlayer(_nextPlayerId, team,
            _config.width, _config.height);
        if (egg != nullptr) {
            client.player().x = egg->x;
            client.player().y = egg->y;
        }
        _foodManager.start(client);
        ++_nextPlayerId;
        GuiBroadcaster::send(_clients,
            GuiBroadcaster::makePnw(client.player()));
        client.output().append(std::to_string(getAvailableSlots(team))
            + "\n" + std::to_string(_config.width) + " "
            + std::to_string(_config.height) + "\n");
        return true;
    }
    return false;
}

int Server::getConnectedPlayers(const std::string &team) const
{
    int connected = 0;

    for (const auto &client : _clients) {
        if (client.getType() == ClientType::Ai && client.hasPlayer()
            && client.isAlive() && client.player().team == team)
            ++connected;
    }
    return connected;
}

int Server::getAliveEggs(const std::string &team) const
{
    int eggs = 0;

    for (const Egg &egg : _world.getEggs()) {
        if (egg.alive && egg.team == team)
            eggs++;
    }
    return eggs;
}

Egg *Server::claimEgg(const std::string &team)
{
    for (Egg &egg : _world.getEggs()) {
        if (!egg.alive || egg.team != team)
            continue;
        egg.alive = false;
        return &egg;
    }
    return nullptr;
}

int Server::getAvailableSlots(const std::string &team) const
{
    int available = _config.clientsNb - getConnectedPlayers(team);

    available += getAliveEggs(team);
    if (available < 0)
        return 0;
    return available;
}

int Server::countTeamPlayersAtLevel(const std::string &team, int level) const
{
    int count = 0;

    for (const auto &client : _clients) {
        if (client.getType() == ClientType::Ai && client.hasPlayer()
            && client.isAlive() && !client.shouldCloseAfterWrite()
            && client.player().team == team && client.player().level >= level)
            ++count;
    }
    return count;
}

std::string Server::findWinningTeam() const
{
    for (const auto &team : _config.teams) {
        if (countTeamPlayersAtLevel(team, GameRules::WinningLevel)
            >= GameRules::WinningPlayers)
            return team;
    }
    return "";
}

void Server::endGame(const std::string &team)
{
    std::string message = GuiEvents::seg(team);

    if (_gameEnded)
        return;
    _gameEnded = true;
    _winningTeam = team;
    _gameEndTime = std::chrono::steady_clock::now();
    for (auto &client : _clients) {
        if (!client.isAlive())
            continue;
        client.clearRunningCommand();
        client.output().append(message);
    }
}

void Server::checkVictoryCondition()
{
    std::string team;

    if (_gameEnded)
        return;
    team = findWinningTeam();
    if (!team.empty())
        endGame(team);
}

bool Server::victoryDelayExpired() const
{
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - _gameEndTime).count();

    return elapsed >= GameRules::VictoryScreenDurationMs;
}

void Server::closeClientsAfterVictoryDelay()
{
    if (!_gameEnded || !victoryDelayExpired())
        return;
    for (std::size_t i = 0; i < _clients.size(); ++i) {
        if (!_clients[i].isAlive())
            continue;
        if (!_clients[i].output().empty()) {
            _clients[i].markForClose();
            continue;
        }
        closeClient(i);
    }
    removeDeadClients();
}

int Server::getCommandDuration(CommandType type) const
{
    if (type == CommandType::Inventory)
        return 1;
    if (type == CommandType::ConnectNbr)
        return 0;
    if (type == CommandType::Incantation)
        return 300;
    if (type == CommandType::Fork)
        return 42;
    return 7;
}

void Server::startNextCommand(Client &client)
{
    if (client.hasRunningCommand() || client.commands().empty())
        return;
    Command command = client.commands().pop();

    if (command.getType() == CommandType::Incantation
        && !_commandExecutor.startIncantation(client)) {
        client.output().append("ko\n");
        return;
    }
    long long milliseconds = getCommandDuration(command.getType())
        * 1000LL / _config.freq;
    client.startCommand(command, std::chrono::steady_clock::now()
        + std::chrono::milliseconds(milliseconds));
}

void Server::finishCommand(Client &client)
{
    if (!client.commandFinished())
        return;
    Command command = client.runningCommand();

    client.clearRunningCommand();
    if (command.getType() == CommandType::Incantation) {
        _commandExecutor.finishIncantation(client);
        checkVictoryCondition();
    } else
        _commandExecutor.execute(client, command);
}

void Server::updateAiCommands()
{
    for (auto &client : _clients) {
        if (_gameEnded)
            return;
        if (!client.isAlive() || client.getType() != ClientType::Ai
            || client.shouldCloseAfterWrite())
            continue;
        if (client.isFrozen()) {
            if (client.hasRunningCommand()
                && client.runningCommand().getType() == CommandType::Incantation)
                finishCommand(client);
            continue;
        }
        finishCommand(client);
        startNextCommand(client);
    }
}

int Server::getVictoryPollTimeout() const
{
    auto now = std::chrono::steady_clock::now();
    auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
        now - _gameEndTime).count();
    long long remaining = GameRules::VictoryScreenDurationMs - elapsed;

    if (remaining < 0)
        remaining = 0;
    return static_cast<int>(remaining);
}

int Server::getPollTimeout() const
{
    long long timeout = _resourceManager.timeUntilUpdate();

    if (_gameEnded)
        return getVictoryPollTimeout();
    long long foodTimeout = _foodManager.timeUntilUpdate();
    auto now = std::chrono::steady_clock::now();

    if (foodTimeout >= 0 && (timeout < 0 || foodTimeout < timeout))
        timeout = foodTimeout;
    for (const auto &client : _clients) {
        if (!client.hasRunningCommand())
            continue;
        long long remaining = std::chrono::duration_cast<
            std::chrono::milliseconds>(client.commandEnd() - now).count();
        if (remaining < 0)
            remaining = 0;
        if (timeout < 0 || remaining < timeout)
            timeout = remaining;
    }
    return static_cast<int>(timeout);
}
