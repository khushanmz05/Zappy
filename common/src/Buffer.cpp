#include "Buffer.hpp"

void Buffer::append(const std::string &data)
{
    _data += data;
}

void Buffer::append(const char *data, std::size_t size)
{
    _data.append(data, size);
}

bool Buffer::hasLine() const
{
    return _data.find('\n') != std::string::npos;
}

std::string Buffer::popLine()
{
    std::size_t pos = _data.find('\n');
    std::string line;

    if (pos == std::string::npos)
        return "";
    line = _data.substr(0, pos);
    _data.erase(0, pos + 1);
    return line;
}

bool Buffer::empty() const
{
    return _data.empty();
}

std::size_t Buffer::size() const
{
    return _data.size();
}

const std::string &Buffer::data() const
{
    return _data;
}

void Buffer::consume(std::size_t size)
{
    if (size >= _data.size()) {
        _data.clear();
        return;
    }
    _data.erase(0, size);
}