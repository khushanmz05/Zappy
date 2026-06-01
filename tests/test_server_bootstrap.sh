#!/bin/bash

SERVER="./zappy_server"
PORT=4242
PID=""

GREEN="\033[0;32m"
RED="\033[0;31m"
RESET="\033[0m"

fail()
{
    echo -e "${RED}FAIL:${RESET} $1"
    stop_server
    exit 1
}

pass()
{
    echo -e "${GREEN}PASS:${RESET} $1"
}

stop_server()
{
    if [ -n "$PID" ]; then
        kill "$PID" 2>/dev/null
        wait "$PID" 2>/dev/null
    fi
}

build_server()
{
    g++ -std=c++17 -Wall -Wextra -Werror \
        server/Server.cpp common/Socket.cpp \
        -o zappy_server || fail "server compilation failed"
}

start_server()
{
    $SERVER -p $PORT -x 10 -y 10 -n team1 team2 -c 5 -f 100 \
        >/tmp/zappy_server_test.log 2>&1 &
    PID=$!
    sleep 0.3

    if ! kill -0 "$PID" 2>/dev/null; then
        cat /tmp/zappy_server_test.log
        fail "server did not start"
    fi
}

test_ai_handshake()
{
    OUTPUT=$(printf "team1\n" | timeout 2 nc -w 1 localhost $PORT)

    echo "$OUTPUT" | grep -q "WELCOME" || fail "AI did not receive WELCOME"
    echo "$OUTPUT" | grep -q "5" || fail "AI did not receive client number"
    echo "$OUTPUT" | grep -q "10 10" || fail "AI did not receive map size"

    pass "AI handshake"
}

test_gui_handshake()
{
    OUTPUT=$(printf "GRAPHIC\n" | timeout 2 nc -w 1 localhost $PORT)

    echo "$OUTPUT" | grep -q "WELCOME" || fail "GUI did not receive WELCOME"
    echo "$OUTPUT" | grep -q "msz 10 10" || fail "GUI did not receive map size"

    pass "GUI handshake"
}

test_wrong_team()
{
    OUTPUT=$(printf "wrongteam\n" | timeout 2 nc -w 1 localhost $PORT)

    echo "$OUTPUT" | grep -q "WELCOME" || fail "wrong team did not receive WELCOME"
    echo "$OUTPUT" | grep -q "ko" || fail "wrong team did not receive ko"

    pass "wrong team rejected"
}

test_unknown_command_after_auth()
{
    OUTPUT=$(printf "team1\nhello\n" | timeout 2 nc -w 1 localhost $PORT)

    echo "$OUTPUT" | grep -q "WELCOME" || fail "client did not receive WELCOME"
    echo "$OUTPUT" | grep -q "10 10" || fail "client did not authenticate"
    echo "$OUTPUT" | grep -q "ko" || fail "unknown command did not receive ko"

    pass "unknown command after auth"
}

trap stop_server EXIT

build_server
start_server

test_ai_handshake
test_gui_handshake
test_wrong_team
test_unknown_command_after_auth

stop_server
echo -e "${GREEN}All server bootstrap tests passed.${RESET}"