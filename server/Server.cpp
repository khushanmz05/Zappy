#include <iostream>
#include <poll.h>
#include <string>
#include <unistd.h>
#include <vector>
#include <sys/socket.h>

int createServerSocket(int port);
int setNonBlocking(int fd);

struct Config {
    int port = 0;
    int width = 0;
    int height = 0;
    int clientsNb = 0;
    int freq = 100;
    std::vector<std::string> teams;
};

struct Client {
    int fd;
    std::string input;
    std::string output;
    bool isGraphic = false;
    bool authenticated = false;
};

static bool isOption(const std::string &arg)
{
    return arg.size() > 0 && arg[0] == '-';
}

static Config parseArgs(int ac, char **av)
{
    Config config;

    for (int i = 1; i < ac; ++i) {
        std::string arg = av[i];

        if (arg == "-p" && i + 1 < ac)
            config.port = std::stoi(av[++i]);
        else if (arg == "-x" && i + 1 < ac)
            config.width = std::stoi(av[++i]);
        else if (arg == "-y" && i + 1 < ac)
            config.height = std::stoi(av[++i]);
        else if (arg == "-c" && i + 1 < ac)
            config.clientsNb = std::stoi(av[++i]);
        else if (arg == "-f" && i + 1 < ac)
            config.freq = std::stoi(av[++i]);
        else if (arg == "-n") {
            while (i + 1 < ac && !isOption(av[i + 1]))
                config.teams.push_back(av[++i]);
        }
    }
    return config;
}

static void validateConfig(const Config &config)
{
    if (config.port <= 0 || config.width <= 0 || config.height <= 0)
        throw std::runtime_error("invalid map or port argument");
    if (config.clientsNb <= 0 || config.freq <= 0)
        throw std::runtime_error("invalid clients number or frequency");
    if (config.teams.empty())
        throw std::runtime_error("no team provided");
}

class Server {
public:
    explicit Server(const Config &config) : _config(config)
    {
        _serverFd = createServerSocket(_config.port);
    }

    ~Server()
    {
        for (auto &client : _clients)
            close(client.fd);
        if (_serverFd != -1)
            close(_serverFd);
    }

    void run()
    {
        while (true) {
            buildPollFds();
            if (poll(_fds.data(), _fds.size(), -1) == -1)
                throw std::runtime_error("poll failed");
            handlePollEvents();
        }
    }

private:
    Config _config;
    int _serverFd = -1;
    std::vector<Client> _clients;
    std::vector<pollfd> _fds;

    void buildPollFds()
    {
        _fds.clear();
        _fds.push_back({_serverFd, POLLIN, 0});
        for (auto &client : _clients) {
            short events = POLLIN;

            if (!client.output.empty())
                events |= POLLOUT;
            _fds.push_back({client.fd, events, 0});
        }
    }

    void handlePollEvents()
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

    void acceptClient()
    {
        int fd = accept(_serverFd, nullptr, nullptr);

        if (fd == -1)
            return;
        setNonBlocking(fd);
        _clients.push_back({fd, "", "WELCOME\n", false, false});
        std::cout << "New client connected: " << fd << std::endl;
    }

    void readClient(std::size_t index)
    {
        char buffer[1024];
        int size = read(_clients[index].fd, buffer, sizeof(buffer) - 1);

        if (size <= 0) {
            closeClient(index);
            return;
        }
        buffer[size] = '\0';
        _clients[index].input += buffer;
        processClientLines(_clients[index]);
    }

    void writeClient(std::size_t index)
    {
        Client &client = _clients[index];
        int size = write(client.fd, client.output.c_str(), client.output.size());

        if (size <= 0) {
            closeClient(index);
            return;
        }
        client.output.erase(0, size);
    }

    void processClientLines(Client &client)
    {
        std::size_t pos = client.input.find('\n');

        while (pos != std::string::npos) {
            std::string line = client.input.substr(0, pos);
            client.input.erase(0, pos + 1);
            handleLine(client, line);
            pos = client.input.find('\n');
        }
    }

    void handleLine(Client &client, const std::string &line)
    {
        if (!client.authenticated) {
            authenticateClient(client, line);
            return;
        }
        client.output += "ko\n";
    }

    void authenticateClient(Client &client, const std::string &line)
    {
        if (line == "GRAPHIC") {
            client.isGraphic = true;
            client.authenticated = true;
            client.output += "msz " + std::to_string(_config.width) + " "
                + std::to_string(_config.height) + "\n";
            return;
        }
        for (const auto &team : _config.teams) {
            if (line == team) {
                client.authenticated = true;
                client.output += std::to_string(_config.clientsNb) + "\n";
                client.output += std::to_string(_config.width) + " "
                    + std::to_string(_config.height) + "\n";
                return;
            }
        }
        client.output += "ko\n";
    }

    void closeClient(std::size_t index)
    {
        close(_clients[index].fd);
        _clients[index].fd = -1;
    }

    void removeDeadClients()
    {
        std::vector<Client> alive;

        for (auto &client : _clients) {
            if (client.fd != -1)
                alive.push_back(client);
        }
        _clients = alive;
    }
};

int main(int ac, char **av)
{
    try {
        Config config = parseArgs(ac, av);

        validateConfig(config);
        Server server(config);
        server.run();
    } catch (const std::exception &error) {
        std::cerr << "zappy_server: " << error.what() << std::endl;
        return 84;
    }
    return 0;
}