#!/bin/bash

g++ -std=c++17 -Wall -Wextra -Werror \
    -Iserver/include -Icommon/include \
    tests/test_gui_protocol.cpp \
    server/src/protocol/GuiProtocol.cpp \
    -o /tmp/test_gui_protocol

if [ $? -ne 0 ]; then
    echo "FAIL: GUI protocol compilation failed"
    exit 84
fi

/tmp/test_gui_protocol
STATUS=$?

rm -f /tmp/test_gui_protocol

exit $STATUS