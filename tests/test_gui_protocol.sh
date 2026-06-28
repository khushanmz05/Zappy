#!/bin/bash

BIN="/tmp/test_gui_protocol"
trap 'rm -f "$BIN"' EXIT

g++ -std=c++17 -Wall -Wextra -Werror \
    -Iserver/include -Icommon/include \
    tests/test_gui_protocol.cpp \
    server/src/protocol/GuiProtocol.cpp \
    common/src/World.cpp \
    -o "$BIN" || exit 84

"$BIN"
