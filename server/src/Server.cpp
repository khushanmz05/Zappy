#include "Server.hpp"
#include "CommandParser.hpp"
#include "Socket.hpp"
#include "GuiProtocol.hpp"

static std::string cleanLine(const std::string &line)
{
    std::size_t end = line.find_last_not_of(" \t\r");

    if (end == std::string::npos)
        return "";
    return line.substr(0, end + 1);
}

Server::Server(const Config &config)
    : _config(config), _serverFd(-1), _nextPlayerId(1)
{
    _world.resize(_config.width, _config.height);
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
    int timeout = 0;

    while (true) {
        updateAiCommands();
        updateFoodTimers();
        buildPollFds();
        timeout = getPollTimeout();
        if (poll(_fds.data(), _fds.size(), timeout) == -1) {
            if (errno == EINTR)
                continue;
            throw std::runtime_error("poll failed");
        }
        handlePollEvents();
        updateAiCommands();
        updateFoodTimers();
    }
}

void Server::executeCommand(Client &client, const Command &command)
{
    switch (command.getType()) {
        case CommandType::Inventory:
            client.output().append(executeInventory(client));
            break;
        case CommandType::Look:
            client.output().append(executeLook(client));
            break;
        case CommandType::Forward:
        case CommandType::Right:
        case CommandType::Left:
            client.output().append(executeMove(client, command.getType()));
            break;
        case CommandType::Take:
            client.output().append(
                executeTake(client, command.getArgument()));
            break;
        case CommandType::Set:
            client.output().append(
                executeSet(client, command.getArgument()));
            break;
        case CommandType::ConnectNbr:
            client.output().append(executeConnectNbr(client));
            break;
        default:
            client.output().append("ko\n");
            break;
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

void Server::processClientLines(Client &client)
{
    while (client.input().hasLine()) {
        std::string line = cleanLine(client.input().popLine());

        handleLine(client, line);
    }
}

void Server::handleGuiCommand(Client &client, const std::string &line)
{
    client.output().append(GuiProtocol::handleCommand(_config, _world,
        getPlayerStates(), line));
}

void Server::handleLine(Client &client, const std::string &line)
{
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

    if (!command.isValid()) {
        client.output().append("ko\n");
        return;
    }
    if (!client.commands().push(command))
        client.output().append("ko\n");
}

void Server::authenticateClient(Client &client, const std::string &line)
{
    if (line == "GRAPHIC") {
        authenticateGui(client);
        return;
    }
    if (authenticateAi(client, line))
        return;
    client.output().append("ko\n");
}

void Server::authenticateGui(Client &client)
{
    client.setType(ClientType::Gui);
    client.setAuthenticated(true);
    client.output().append("msz ");
    client.output().append(std::to_string(_config.width));
    client.output().append(" ");
    client.output().append(std::to_string(_config.height));
    client.output().append("\n");
    client.output().append(GuiProtocol::handleCommand(_config, _world,
        getPlayerStates(), "mct"));
    for (const auto &team : _config.teams)
        client.output().append("tna " + team + "\n");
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
        client.setType(ClientType::Ai);
        client.setAuthenticated(true);
        client.createPlayer(_nextPlayerId, team,
            _config.width, _config.height);
        client.startFoodTimer(std::chrono::steady_clock::now()
            + std::chrono::milliseconds(getFoodTickMilliseconds()));
        ++_nextPlayerId;
        client.output().append(std::to_string(getAvailableSlots(team)));
        client.output().append("\n");
        client.output().append(std::to_string(_config.width));
        client.output().append(" ");
        client.output().append(std::to_string(_config.height));
        client.output().append("\n");
        return true;
    }
    return false;
}

void Server::closeClient(std::size_t index)
{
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

std::vector<PlayerState> Server::getPlayerStates() const
{
    std::vector<PlayerState> players;

    for (const auto &client : _clients) {
        if (client.getType() == ClientType::Ai && client.hasPlayer())
            players.push_back(client.player());
    }
    return players;
}

std::string Server::executeInventory(const Client &client) const
{
    static const std::array<std::string, 7> names = {
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    };
    std::string response = "[";

    for (std::size_t i = 0; i < names.size(); ++i) {
        if (i != 0)
            response += ", ";
        response += names[i] + " "
            + std::to_string(client.player().inventory[i]);
    }
    return response + "]\n";
}

static std::string tileContent(const Tile &tile)
{
    static const std::array<std::string, 7> names = {
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    };
    std::string content = "player";

    for (std::size_t i = 0; i < names.size(); ++i) {
        for (int amount = 0; amount < tile.resources[i]; ++amount)
            content += " " + names[i];
    }
    return content;
}

std::string Server::executeLook(const Client &client) const
{
    const PlayerState &player = client.player();
    const Tile &tile = _world.getTile(player.x, player.y);

    return "[" + tileContent(tile) + "]\n";
}

static int wrapCoordinate(int value, int limit)
{
    if (value < 0)
        return limit - 1;
    if (value >= limit)
        return 0;
    return value;
}

std::string Server::executeMove(Client &client, CommandType type)
{
    PlayerState &player = client.player();

    if (type == CommandType::Right)
        player.orientation = player.orientation % 4 + 1;
    if (type == CommandType::Left)
        player.orientation = (player.orientation + 2) % 4 + 1;
    if (type != CommandType::Forward)
        return "ok\n";
    if (player.orientation == 1)
        --player.y;
    if (player.orientation == 2)
        ++player.x;
    if (player.orientation == 3)
        ++player.y;
    if (player.orientation == 4)
        --player.x;
    player.x = wrapCoordinate(player.x, _world.getWidth());
    player.y = wrapCoordinate(player.y, _world.getHeight());
    return "ok\n";
}

static int resourceIndex(const std::string &resource)
{
    static const std::array<std::string, 7> names = {
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    };

    for (std::size_t i = 0; i < names.size(); ++i) {
        if (names[i] == resource)
            return static_cast<int>(i);
    }
    return -1;
}

std::string Server::executeTake(Client &client,
    const std::string &resource)
{
    int index = resourceIndex(resource);
    PlayerState &player = client.player();
    Tile &tile = _world.getTile(player.x, player.y);

    if (index < 0 || tile.resources[index] <= 0)
        return "ko\n";
    --tile.resources[index];
    ++player.inventory[static_cast<std::size_t>(index)];
    return "ok\n";
}

std::string Server::executeSet(Client &client,
    const std::string &resource)
{
    int index = resourceIndex(resource);
    PlayerState &player = client.player();
    Tile &tile = _world.getTile(player.x, player.y);

    if (index < 0
        || player.inventory[static_cast<std::size_t>(index)] <= 0)
        return "ko\n";
    --player.inventory[static_cast<std::size_t>(index)];
    ++tile.resources[index];
    return "ok\n";
}

std::string Server::executeConnectNbr(const Client &client) const
{
    return std::to_string(getAvailableSlots(client.player().team)) + "\n";
}

int Server::getConnectedPlayers(const std::string &team) const
{
    int connected = 0;

    for (const auto &client : _clients) {
        if (client.getType() != ClientType::Ai)
            continue;
        if (!client.hasPlayer())
            continue;
        if (!client.isAlive())
            continue;
        if (client.player().team == team)
            ++connected;
    }
    return connected;
}

int Server::getAvailableSlots(const std::string &team) const
{
    int available = _config.clientsNb - getConnectedPlayers(team);

    if (available < 0)
        return 0;
    return available;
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
    Command command;
    int duration = 0;
    long long milliseconds = 0;

    if (client.hasRunningCommand() || client.commands().empty())
        return;
    command = client.commands().pop();
    duration = getCommandDuration(command.getType());
    milliseconds = duration * 1000LL / _config.freq;
    client.startCommand(command, std::chrono::steady_clock::now()
        + std::chrono::milliseconds(milliseconds));
}

void Server::finishCommand(Client &client)
{
    Command command;

    if (!client.commandFinished())
        return;
    command = client.runningCommand();
    client.clearRunningCommand();
    executeCommand(client, command);
}

void Server::updateAiCommands()
{
    for (auto &client : _clients) {
        if (!client.isAlive())
            continue;
        if (client.getType() != ClientType::Ai)
            continue;
        if (client.shouldCloseAfterWrite())
            continue;
        finishCommand(client);
        startNextCommand(client);
    }
}

long long Server::getFoodTickMilliseconds() const
{
    return 126000LL / _config.freq;
}

void Server::broadcastToGui(const std::string &message)
{
    for (auto &client : _clients) {
        if (!client.isAlive())
            continue;
        if (client.getType() != ClientType::Gui)
            continue;
        if (!client.isAuthenticated())
            continue;
        client.output().append(message);
    }
}

void Server::killPlayer(Client &client)
{
    int playerId = client.player().id;

    client.clearRunningCommand();
    client.output().append("dead\n");
    client.markForClose();
    broadcastToGui("pdi #" + std::to_string(playerId) + "\n");
}

void Server::consumePlayerFood(Client &client)
{
    PlayerState &player = client.player();

    if (player.inventory[0] > 0)
        --player.inventory[0];
    if (player.inventory[0] <= 0) {
        killPlayer(client);
        return;
    }
    client.scheduleNextFoodTick(std::chrono::steady_clock::now()
        + std::chrono::milliseconds(getFoodTickMilliseconds()));
}

void Server::updateFoodTimers()
{
    for (auto &client : _clients) {
        if (!client.isAlive())
            continue;
        if (client.getType() != ClientType::Ai)
            continue;
        if (!client.hasPlayer())
            continue;
        if (client.shouldCloseAfterWrite())
            continue;
        if (client.foodTickFinished())
            consumePlayerFood(client);
    }
}

int Server::getPollTimeout() const
{
    int timeout = -1;
    auto now = std::chrono::steady_clock::now();

    for (const auto &client : _clients) {
        if (client.hasRunningCommand()) {
            auto remaining = std::chrono::duration_cast<
                std::chrono::milliseconds>(client.commandEnd() - now).count();

            if (remaining < 0)
                remaining = 0;
            if (timeout == -1 || remaining < timeout)
                timeout = static_cast<int>(remaining);
        }
        if (client.getType() == ClientType::Ai && client.hasPlayer()
            && !client.shouldCloseAfterWrite()) {
            auto remaining = std::chrono::duration_cast<
                std::chrono::milliseconds>(client.foodTickEnd() - now).count();

            if (remaining < 0)
                remaining = 0;
            if (timeout == -1 || remaining < timeout)
                timeout = static_cast<int>(remaining);
        }
    }
    return timeout;
}
