#pragma once

#include <ostream>
#include <streambuf>
#include <iostream>

class AiNullBuffer : public std::streambuf {
public:
    int overflow(int character) override
    {
        return character;
    }
};

inline std::ostream &aiDebugLog()
{
    static AiNullBuffer buffer;
    static std::ostream stream(&buffer);

    return std::cout;
}
