#!/bin/bash

GREEN="\033[0;32m"
RED="\033[0;31m"
RESET="\033[0m"

g++ -std=c++17 -Wall -Wextra -Werror \
    -Iserver/include -Icommon/include \
    tests/test_command_parser.cpp \
    server/src/protocol/Command.cpp \
    server/src/protocol/CommandParser.cpp \
    -o /tmp/test_command_parser

if [ $? -ne 0 ]; then
    echo -e "${RED}FAIL:${RESET} command parser compilation failed"
    exit 84
fi

/tmp/test_command_parser
STATUS=$?

rm -f /tmp/test_command_parser

if [ $STATUS -ne 0 ]; then
    echo -e "${RED}FAIL:${RESET} command parser tests failed"
    exit 84
fi

echo -e "${GREEN}PASS:${RESET} command parser"