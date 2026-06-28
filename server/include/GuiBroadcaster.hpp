#pragma once

#include "Client.hpp"
#include "World.hpp"

#include <string>
#include <vector>

class GuiBroadcaster {
public:
    static void send(std::vector<Client> &clients, const std::string &message);
};
