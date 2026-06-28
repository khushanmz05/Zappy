#ifndef RESOURCE_HPP
#define RESOURCE_HPP

#include <array>
#include <cstddef>
#include <string>

namespace Resource {
    constexpr std::size_t COUNT = 7;

    enum Index {
        FOOD = 0,
        LINEMATE,
        DERAUMERE,
        SIBUR,
        MENDIANE,
        PHIRAS,
        THYSTAME
    };

    inline const std::array<const char *, COUNT> NAMES = {
        "food", "linemate", "deraumere", "sibur",
        "mendiane", "phiras", "thystame"
    };

    inline const std::array<double, COUNT> DENSITIES = {
        0.5, 0.3, 0.15, 0.1, 0.1, 0.08, 0.05
    };

    inline int indexOf(const std::string &name)
    {
        for (std::size_t i = 0; i < NAMES.size(); ++i) {
            if (name == NAMES[i])
                return static_cast<int>(i);
        }
        return -1;
    }
}

#endif // RESOURCE_HPP
