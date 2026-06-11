#include "CommandParser.hpp"

#include <iostream>
#include <string>

static int g_failures = 0;

static void expectCommand(
    const std::string &line,
    CommandType expectedType,
    const std::string &expectedArgument
)
{
    Command command = CommandParser::parseAiCommand(line);

    if (!command.isValid()) {
        std::cerr << "FAIL: '" << line << "' parsed as invalid" << std::endl;
        ++g_failures;
        return;
    }
    if (command.getType() != expectedType) {
        std::cerr << "FAIL: '" << line << "' has wrong type" << std::endl;
        ++g_failures;
    }
    if (command.getArgument() != expectedArgument) {
        std::cerr << "FAIL: '" << line << "' has wrong argument: '"
            << command.getArgument() << "'" << std::endl;
        ++g_failures;
    }
}

static void expectInvalid(const std::string &line)
{
    Command command = CommandParser::parseAiCommand(line);

    if (command.isValid()) {
        std::cerr << "FAIL: '" << line << "' should be invalid" << std::endl;
        ++g_failures;
    }
}

static void testSimpleCommands()
{
    expectCommand("Forward", CommandType::Forward, "");
    expectCommand("Right", CommandType::Right, "");
    expectCommand("Left", CommandType::Left, "");
    expectCommand("Look", CommandType::Look, "");
    expectCommand("Inventory", CommandType::Inventory, "");
    expectCommand("Connect_nbr", CommandType::ConnectNbr, "");
    expectCommand("Fork", CommandType::Fork, "");
    expectCommand("Eject", CommandType::Eject, "");
    expectCommand("Incantation", CommandType::Incantation, "");
}

static void testCommandsWithArguments()
{
    expectCommand("Take food", CommandType::Take, "food");
    expectCommand("Take linemate", CommandType::Take, "linemate");
    expectCommand("Take deraumere", CommandType::Take, "deraumere");
    expectCommand("Take sibur", CommandType::Take, "sibur");
    expectCommand("Take mendiane", CommandType::Take, "mendiane");
    expectCommand("Take phiras", CommandType::Take, "phiras");
    expectCommand("Take thystame", CommandType::Take, "thystame");

    expectCommand("Set food", CommandType::Set, "food");
    expectCommand("Set sibur", CommandType::Set, "sibur");

    expectCommand("Broadcast hello", CommandType::Broadcast, "hello");
    expectCommand("Broadcast hello team", CommandType::Broadcast, "hello team");
}

static void testInvalidCommands()
{
    expectInvalid("");
    expectInvalid("Unknown");
    expectInvalid("Forward now");
    expectInvalid("Take");
    expectInvalid("Take ");
    expectInvalid("Take invalid");
    expectInvalid("Set");
    expectInvalid("Set ");
    expectInvalid("Set invalid");
    expectInvalid("Broadcast");
    expectInvalid("Broadcast ");
}

int main()
{
    testSimpleCommands();
    testCommandsWithArguments();
    testInvalidCommands();

    if (g_failures != 0) {
        std::cerr << g_failures << " command parser test(s) failed"
            << std::endl;
        return 84;
    }
    std::cout << "All command parser tests passed." << std::endl;
    return 0;
}