#include "CommandQueue.hpp"

#include <iostream>
#include <string>

static int g_failures = 0;

static void fail(const std::string &message)
{
    std::cerr << "FAIL: " << message << std::endl;
    ++g_failures;
}

static void expect(bool condition, const std::string &message)
{
    if (!condition)
        fail(message);
}

static void testEmptyQueue()
{
    CommandQueue queue;

    expect(queue.empty(), "new queue should be empty");
    expect(queue.size() == 0, "new queue size should be 0");
    expect(!queue.full(), "new queue should not be full");
}

static void testPushValidCommand()
{
    CommandQueue queue;
    Command command(CommandType::Forward, "");

    expect(queue.push(command), "valid command should be pushed");
    expect(!queue.empty(), "queue should not be empty after push");
    expect(queue.size() == 1, "queue size should be 1 after push");
    expect(queue.front().getType() == CommandType::Forward,
        "front command should be Forward");
}

static void testRejectInvalidCommand()
{
    CommandQueue queue;
    Command invalid;

    expect(!queue.push(invalid), "invalid command should be rejected");
    expect(queue.empty(), "queue should stay empty after invalid command");
}

static void testQueueLimit()
{
    CommandQueue queue;
    Command command(CommandType::Forward, "");

    for (std::size_t i = 0; i < CommandQueue::MAX_SIZE; ++i)
        expect(queue.push(command), "command should fit before limit");
    expect(queue.full(), "queue should be full");
    expect(queue.size() == CommandQueue::MAX_SIZE,
        "queue should have max size");
    expect(!queue.push(command), "11th command should be rejected");
    expect(queue.size() == CommandQueue::MAX_SIZE,
        "queue size should stay max after rejected command");
}

static void testFifoOrder()
{
    CommandQueue queue;

    queue.push(Command(CommandType::Forward, ""));
    queue.push(Command(CommandType::Take, "food"));
    queue.push(Command(CommandType::Broadcast, "hello"));

    expect(queue.pop().getType() == CommandType::Forward,
        "first command should be Forward");
    expect(queue.pop().getType() == CommandType::Take,
        "second command should be Take");
    expect(queue.pop().getType() == CommandType::Broadcast,
        "third command should be Broadcast");
    expect(queue.empty(), "queue should be empty after popping all commands");
}

int main()
{
    testEmptyQueue();
    testPushValidCommand();
    testRejectInvalidCommand();
    testQueueLimit();
    testFifoOrder();

    if (g_failures != 0) {
        std::cerr << g_failures << " command queue test(s) failed"
            << std::endl;
        return 84;
    }
    std::cout << "All command queue tests passed." << std::endl;
    return 0;
}