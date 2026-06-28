#include "AiClient.hpp"
#include "AiLog.hpp"
#include <cerrno>
#include <cstring>
#include <fcntl.h>
#include <iostream>
#include <netdb.h>
#include <sstream>
#include <stdexcept>
#include <sys/socket.h>
#include <unistd.h>

AiClient::AiClient(const Args &args) : _args(args)
{
}

AiClient::~AiClient()
{
    if (_socket != -1)
        close(_socket);
}

void AiClient::connectToServer()
{
    addrinfo hints{};
    addrinfo *addresses = nullptr;
    std::string port = std::to_string(_args.port);

    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;
    if (getaddrinfo(_args.host.c_str(), port.c_str(), &hints, &addresses) != 0)
        throw std::runtime_error("cannot resolve server host");
    for (addrinfo *address = addresses; address != nullptr;
        address = address->ai_next) {
        _socket = socket(address->ai_family, address->ai_socktype,
            address->ai_protocol);
        if (_socket == -1)
            continue;
        fcntl(_socket, F_SETFD, FD_CLOEXEC);
        if (connect(_socket, address->ai_addr, address->ai_addrlen) == 0)
            break;
        close(_socket);
        _socket = -1;
    }
    freeaddrinfo(addresses);
    if (_socket == -1)
        throw std::runtime_error("cannot connect to server");
}

void AiClient::sendLine(const std::string &line)
{
    std::string message = line + "\n";
    std::size_t sent = 0;

    aiDebugLog() << "AI -> " << line << std::endl;
    while (sent < message.size()) {
        ssize_t size = send(_socket, message.data() + sent,
            message.size() - sent, MSG_NOSIGNAL);

        if (size == -1 && errno == EINTR)
            continue;
        if (size <= 0) {
            _alive = false;
            throw std::runtime_error("server connection closed");
        }
        sent += size;
    }
}

std::string AiClient::readLine()
{
    char buffer[1024];

    while (true) {
        std::size_t newline = _receiveBuffer.find('\n');

        if (newline != std::string::npos) {
            std::string line = _receiveBuffer.substr(0, newline);

            _receiveBuffer.erase(0, newline + 1);
            if (!line.empty() && line.back() == '\r')
                line.pop_back();
            aiDebugLog() << "Server -> " << line << std::endl;
            return line;
        }
        ssize_t size = recv(_socket, buffer, sizeof(buffer), 0);
        if (size == -1 && errno == EINTR)
            continue;
        if (size <= 0) {
            _alive = false;
            throw std::runtime_error("server connection closed");
        }
        _receiveBuffer.append(buffer, static_cast<std::size_t>(size));
    }
}

bool AiClient::isCurrentLevelResponse(const std::string &line) const
{
    const std::string prefix = "Current level: ";
    std::size_t position = prefix.size();

    if (line.rfind(prefix, 0) != 0 || position >= line.size())
        return false;
    while (position < line.size()) {
        if (line[position] < '0' || line[position] > '9')
            return false;
        position++;
    }
    return true;
}

bool AiClient::isNumberResponse(const std::string &line) const
{
    if (line.empty())
        return false;
    for (char character : line) {
        if (character < '0' || character > '9')
            return false;
    }
    return true;
}

bool AiClient::parseBroadcastMessage(const std::string &line,
    BroadcastMessage &message) const
{
    const std::string prefix = "message ";
    std::size_t comma = line.find(',');
    std::string direction;

    if (line.rfind(prefix, 0) != 0 || comma == std::string::npos)
        return false;
    direction = line.substr(prefix.size(), comma - prefix.size());
    if (direction.empty())
        return false;
    for (char character : direction) {
        if (character < '0' || character > '9')
            return false;
    }
    message.direction = std::stoi(direction);
    message.message = line.substr(comma + 1);
    if (!message.message.empty() && message.message.front() == ' ')
        message.message.erase(0, 1);
    return true;
}

int AiClient::levelFromResponse(const std::string &line) const
{
    const std::string prefix = "Current level: ";

    return std::stoi(line.substr(prefix.size()));
}

AiClient::ResponseType AiClient::parseResponse(const std::string &line) const
{
    BroadcastMessage ignored;

    if (line == "ok")
        return ResponseType::Ok;
    if (line == "ko")
        return ResponseType::Ko;
    if (line == "dead")
        return ResponseType::Dead;
    if (line.size() >= 2 && line.front() == '[' && line.back() == ']')
        return ResponseType::Data;
    if (line == "Elevation underway")
        return ResponseType::ElevationUnderway;
    if (isCurrentLevelResponse(line))
        return ResponseType::CurrentLevel;
    if (parseBroadcastMessage(line, ignored))
        return ResponseType::Broadcast;
    if (isNumberResponse(line))
        return ResponseType::Number;
    return ResponseType::Unknown;
}

std::string AiClient::readCommandResponse(ResponseType &type)
{
    std::string line = readLine();

    type = parseResponse(line);
    if (type == ResponseType::Dead)
        _alive = false;
    if (type == ResponseType::ElevationUnderway)
        _elevationUnderway = true;
    if (type == ResponseType::CurrentLevel) {
        _level = levelFromResponse(line);
        _elevationUnderway = false;
        std::cout << "Success: reached level " << _level << std::endl;
    }
    if (type == ResponseType::Broadcast) {
        BroadcastMessage message;
        if (parseBroadcastMessage(line, message))
            _broadcastMessages.push_back(message);
    }
    if (type == ResponseType::Unknown) {
        if (line.empty())
            throw std::runtime_error("unexpected empty server response");
        throw std::runtime_error("unexpected server response: " + line);
    }
    return line;
}

AiClient::ResponseType AiClient::readRegularResponse()
{
    ResponseType type;

    while (_alive) {
        readCommandResponse(type);
        if (type == ResponseType::Broadcast)
            continue;
        if (type == ResponseType::ElevationUnderway)
            continue;
        if (type == ResponseType::CurrentLevel)
            continue;
        if (type == ResponseType::Ko && _elevationUnderway) {
            _elevationUnderway = false;
            continue;
        }
        return type;
    }
    return ResponseType::Dead;
}

void AiClient::connectAndHandshake()
{
    std::string line;
    std::istringstream dimensions;

    connectToServer();
    if (readLine() != "WELCOME")
        throw std::runtime_error("invalid server welcome");
    sendLine(_args.name);
    line = readLine();
    if (line == "ko")
        throw std::runtime_error("team rejected by server");
    try {
        _availableSlots = std::stoi(line);
    } catch (const std::exception &) {
        throw std::runtime_error("invalid client slots response");
    }
    dimensions.str(readLine());
    if (!(dimensions >> _mapWidth >> _mapHeight) || _mapWidth <= 0
        || _mapHeight <= 0)
        throw std::runtime_error("invalid map dimensions response");
}

bool AiClient::forward()
{
    sendLine("Forward");
    return readRegularResponse() == ResponseType::Ok;
}

bool AiClient::right()
{
    sendLine("Right");
    return readRegularResponse() == ResponseType::Ok;
}

bool AiClient::left()
{
    sendLine("Left");
    return readRegularResponse() == ResponseType::Ok;
}

std::string AiClient::look()
{
    ResponseType type = ResponseType::Dead;
    std::string response;

    sendLine("Look");
    while (_alive) {
        response = readCommandResponse(type);
        if (type == ResponseType::Broadcast)
            continue;
        if (type == ResponseType::ElevationUnderway)
            continue;
        if (type == ResponseType::CurrentLevel)
            continue;
        if (type == ResponseType::Ok || type == ResponseType::Ko) {
            _elevationUnderway = false;
            continue;
        }
        break;
    }
    if (type != ResponseType::Data)
        throw std::runtime_error("Look command failed");
    return response;
}

std::string AiClient::inventory()
{
    ResponseType type = ResponseType::Dead;
    std::string response;

    sendLine("Inventory");
    while (_alive) {
        response = readCommandResponse(type);
        if (type == ResponseType::Broadcast)
            continue;
        if (type == ResponseType::ElevationUnderway)
            continue;
        if (type == ResponseType::CurrentLevel)
            continue;
        if (type == ResponseType::Ok || type == ResponseType::Ko) {
            _elevationUnderway = false;
            continue;
        }
        break;
    }
    if (type != ResponseType::Data)
        throw std::runtime_error("Inventory command failed");
    return response;
}

bool AiClient::take(const std::string &resource)
{
    sendLine("Take " + resource);
    return readRegularResponse() == ResponseType::Ok;
}

bool AiClient::set(const std::string &resource)
{
    sendLine("Set " + resource);
    return readRegularResponse() == ResponseType::Ok;
}

bool AiClient::incantation()
{
    ResponseType type = ResponseType::Unknown;
    int previousLevel = _level;

    if (!_elevationUnderway)
        sendLine("Incantation");
    while (_alive) {
        readCommandResponse(type);
        if (type == ResponseType::Broadcast)
            continue;
        if (type == ResponseType::CurrentLevel)
            return _level == previousLevel + 1;
        if (type == ResponseType::Ko || type == ResponseType::Dead) {
            _elevationUnderway = false;
            return false;
        }
    }
    return false;
}

bool AiClient::broadcast(const std::string &message)
{
    ResponseType type;

    sendLine("Broadcast " + message);
    while (_alive) {
        type = readRegularResponse();
        if (type == ResponseType::Ok)
            return true;
        if (type == ResponseType::Ko)
            continue;
        if (type == ResponseType::Dead)
            return false;
    }
    return false;
}

int AiClient::connectNbr()
{
    ResponseType type;

    sendLine("Connect_nbr");
    while (_alive) {
        std::string response = readCommandResponse(type);

        if (type == ResponseType::Broadcast)
            continue;
        if (type == ResponseType::ElevationUnderway)
            continue;
        if (type == ResponseType::CurrentLevel)
            continue;
        if (type == ResponseType::Ko && _elevationUnderway) {
            _elevationUnderway = false;
            continue;
        }
        if (type == ResponseType::Number) {
            _availableSlots = std::stoi(response);
            return _availableSlots;
        }
        if (type == ResponseType::Ok || type == ResponseType::Ko)
            continue;
        if (type == ResponseType::Dead)
            return 0;
        throw std::runtime_error("Connect_nbr command failed");
    }
    return 0;
}

bool AiClient::fork()
{
    sendLine("Fork");
    return readRegularResponse() == ResponseType::Ok;
}

int AiClient::foodAmountFromInventory(const std::string &inventoryResponse)
{
    std::string cleaned = inventoryResponse;
    std::istringstream stream;
    std::string resource;
    int amount = 0;

    for (char &character : cleaned) {
        if (character == '[' || character == ']' || character == ',')
            character = ' ';
    }
    stream.str(cleaned);
    while (stream >> resource) {
        if (!(stream >> amount))
            return 0;
        if (resource == "food")
            return amount < 0 ? 0 : amount;
    }
    return 0;
}

bool AiClient::isAlive() const
{
    return _alive;
}

bool AiClient::hasBroadcastMessage() const
{
    return !_broadcastMessages.empty();
}

AiClient::BroadcastMessage AiClient::popBroadcastMessage()
{
    BroadcastMessage message;

    if (_broadcastMessages.empty())
        return message;
    message = _broadcastMessages.front();
    _broadcastMessages.pop_front();
    return message;
}

int AiClient::currentLevel() const
{
    return _level;
}

int AiClient::availableSlots() const
{
    return _availableSlots;
}

int AiClient::mapWidth() const
{
    return _mapWidth;
}

int AiClient::mapHeight() const
{
    return _mapHeight;
}
