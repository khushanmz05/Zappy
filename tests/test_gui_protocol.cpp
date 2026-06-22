#include "GuiProtocol.hpp"

#include <iostream>
#include <string>
#include <vector>

static int failures = 0;

static void expectEqual(const std::string &actual,
    const std::string &expected, const std::string &name)
{
    if (actual == expected)
        return;
    std::cerr << "FAIL: " << name << "\nExpected: " << expected
        << "Actual: " << actual;
    ++failures;
}

static void expectContains(const std::string &actual,
    const std::string &expected, const std::string &name)
{
    if (actual.find(expected) != std::string::npos)
        return;
    std::cerr << "FAIL: " << name << " missing: " << expected;
    ++failures;
}

static Config makeConfig()
{
    Config config;

    config.port = 4242;
    config.width = 10;
    config.height = 10;
    config.clientsNb = 5;
    config.freq = 100;
    config.teams = {"team1", "team2"};
    return config;
}

static World makeWorld()
{
    World world;

    world.resize(10, 10);
    for (int y = 0; y < world.getHeight(); ++y) {
        for (int x = 0; x < world.getWidth(); ++x) {
            for (int i = 0; i < 7; ++i)
                world.getTile(x, y).resources[i] = 0;
        }
    }
    for (int i = 0; i < 7; ++i)
        world.getTile(2, 3).resources[i] = i + 1;
    return world;
}

static std::vector<PlayerState> makePlayers()
{
    PlayerState player;

    player.id = 42;
    player.x = 4;
    player.y = 7;
    player.orientation = 3;
    player.level = 2;
    player.team = "team1";
    player.inventory = {10, 1, 2, 3, 4, 5, 6};
    return {player};
}

static std::string run(const Config &config, const World &world,
    const std::vector<PlayerState> &players, const std::string &line)
{
    return GuiProtocol::handleCommand(config, world, players, line);
}

static void testMap(const Config &config, const World &world,
    const std::vector<PlayerState> &players)
{
    expectEqual(run(config, world, players, "msz"),
        "msz 10 10\n", "msz");
    expectEqual(run(config, world, players, "bct 2 3"),
        "bct 2 3 1 2 3 4 5 6 7\n", "bct");
    expectEqual(run(config, world, players, "bct"), "sbp\n", "bct args");
    expectEqual(run(config, world, players, "bct -1 0"),
        "sbp\n", "bct negative");
    expectEqual(run(config, world, players, "bct 10 0"),
        "sbp\n", "bct outside");
    std::string map = run(config, world, players, "mct");
    expectContains(map, "bct 0 0 0 0 0 0 0 0 0\n", "mct first");
    expectContains(map, "bct 2 3 1 2 3 4 5 6 7\n", "mct changed");
    expectContains(map, "bct 9 9 0 0 0 0 0 0 0\n", "mct last");
}

static void testServer(const Config &config, const World &world,
    const std::vector<PlayerState> &players)
{
    expectEqual(run(config, world, players, "tna"),
        "tna team1\ntna team2\n", "tna");
    expectEqual(run(config, world, players, "sgt"),
        "sgt 100\n", "sgt");
    expectEqual(run(config, world, players, "unknown"),
        "suc\n", "unknown");
}

static void testPlayers(const Config &config, const World &world,
    const std::vector<PlayerState> &players)
{
    expectEqual(run(config, world, players, "ppo #42"),
        "ppo #42 4 7 3\n", "ppo");
    expectEqual(run(config, world, players, "plv #42"),
        "plv #42 2\n", "plv");
    expectEqual(run(config, world, players, "pin #42"),
        "pin #42 4 7 10 1 2 3 4 5 6\n", "pin");
    expectEqual(run(config, world, players, "ppo #999"),
        "sbp\n", "unknown player");
    expectEqual(run(config, world, players, "pin 42"),
        "sbp\n", "bad player id");
}

int main()
{
    Config config = makeConfig();
    World world = makeWorld();
    std::vector<PlayerState> players = makePlayers();

    testMap(config, world, players);
    testServer(config, world, players);
    testPlayers(config, world, players);
    if (failures != 0)
        return 84;
    std::cout << "All GUI protocol tests passed." << std::endl;
    return 0;
}
