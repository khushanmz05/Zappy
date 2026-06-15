#pragma once

#include <string>

struct Args {
    int port = 0;
    std::string name;
    std::string host = "localhost";
};

Args parseArgs(int ac, char **av);
