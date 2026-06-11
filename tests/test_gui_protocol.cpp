#include "GuiProtocol.hpp"

#include <iostream>
#include <string>

static int g_failures = 0;

static Config makeConfig()
{
    Config config;

    config.port = 4242;
    config.width = 10;
    config.height = 10;
    config.clientsNb = 5;
    config.freq = 100;
    config.teams.push_back("team1");
    config.teams.push_back("team2");
    return config;
}

static void expectEqual(const std::string &actual,
    const std::string &expected, const std::string &name)
{
    if (actual == expected)
        return;
    std::cerr << "FAIL: " << name << std::endl;
    std::cerr << "Expected: " << expected;
    std::cerr << "Actual: " << actual;
    ++g_failures;
}

static void expectContains(const std::string &actual,
    const std::string &expected, const std::string &name)
{
    if (actual.find(expected) != std::string::npos)
        return;
    std::cerr << "FAIL: " << name << std::endl;
    std::cerr << "Missing: " << expected;
    ++g_failures;
}

static void testMsz()
{
    Config config = makeConfig();

    expectEqual(GuiProtocol::handleCommand(config, "msz"),
        "msz 10 10\n", "msz response");
}

static void testBct()
{
    Config config = makeConfig();

    expectEqual(GuiProtocol::handleCommand(config, "bct 2 3"),
        "bct 2 3 0 0 0 0 0 0 0\n", "bct response");
    expectEqual(GuiProtocol::handleCommand(config, "bct"),
        "sbp\n", "bct missing params");
    expectEqual(GuiProtocol::handleCommand(config, "bct 20 3"),
        "sbp\n", "bct invalid x");
    expectEqual(GuiProtocol::handleCommand(config, "bct 2 30"),
        "sbp\n", "bct invalid y");
    expectEqual(GuiProtocol::handleCommand(config, "bct 2 3 extra"),
        "sbp\n", "bct extra param");
}

static void testMct()
{
    Config config = makeConfig();
    std::string response = GuiProtocol::handleCommand(config, "mct");

    expectContains(response, "bct 0 0 0 0 0 0 0 0 0\n",
        "mct first tile");
    expectContains(response, "bct 9 9 0 0 0 0 0 0 0\n",
        "mct last tile");
}

static void testTna()
{
    Config config = makeConfig();
    std::string response = GuiProtocol::handleCommand(config, "tna");

    expectContains(response, "tna team1\n", "tna team1");
    expectContains(response, "tna team2\n", "tna team2");
}

static void testSgt()
{
    Config config = makeConfig();

    expectEqual(GuiProtocol::handleCommand(config, "sgt"),
        "sgt 100\n", "sgt response");
}

static void testUnknown()
{
    Config config = makeConfig();

    expectEqual(GuiProtocol::handleCommand(config, "hello"),
        "suc\n", "unknown command");
}

int main()
{
    testMsz();
    testBct();
    testMct();
    testTna();
    testSgt();
    testUnknown();

    if (g_failures != 0) {
        std::cerr << g_failures << " GUI protocol test(s) failed"
            << std::endl;
        return 84;
    }
    std::cout << "All GUI protocol tests passed." << std::endl;
    return 0;
}