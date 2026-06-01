#pragma once

#include <cstddef>
#include <string>

class Buffer {
public:
    void append(const std::string &data);
    void append(const char *data, std::size_t size);

    bool hasLine() const;
    std::string popLine();

    bool empty() const;
    std::size_t size() const;
    const std::string &data() const;

    void consume(std::size_t size);

private:
    std::string _data;
};