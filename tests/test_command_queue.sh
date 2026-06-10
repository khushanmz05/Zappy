#!/bin/bash

g++ -std=c++17 -Wall -Wextra -Werror \
    -Iserver/include -Icommon/include \
    tests/test_command_queue.cpp \
    server/src/protocol/Command.cpp \
    server/src/protocol/CommandQueue.cpp \
    -o /tmp/test_command_queue

if [ $? -ne 0 ]; then
    echo "FAIL: command queue compilation failed"
    exit 84
fi

/tmp/test_command_queue
STATUS=$?

rm -f /tmp/test_command_queue

exit $STATUS