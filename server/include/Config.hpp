#pragma once

#include <string>
#include <vector>

class Config {
public:
    int port = 0;
    int width = 0;
    int height = 0;
    int clientsNb = 0;
    int freq = 100;
    std::vector<std::string> teams;

    static Config parse(int ac, char **av);
    void validate() const;
};