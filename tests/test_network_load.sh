#!/bin/bash
set -euo pipefail

SERVER="./zappy_server"
HOST="127.0.0.1"
PORT="${ZAPPY_LOAD_TEST_PORT:-4260}"
WIDTH="${ZAPPY_LOAD_TEST_WIDTH:-20}"
HEIGHT="${ZAPPY_LOAD_TEST_HEIGHT:-20}"
AI_CLIENTS="${ZAPPY_LOAD_TEST_AI_CLIENTS:-30}"
GUI_CLIENTS="${ZAPPY_LOAD_TEST_GUI_CLIENTS:-4}"
COMMANDS="${ZAPPY_LOAD_TEST_COMMANDS:-60}"
FREQUENCY="${ZAPPY_LOAD_TEST_FREQUENCY:-100}"
LOG_FILE="/tmp/zappy_network_load_${PORT}.log"
SERVER_PID=""

GREEN="\033[0;32m"
RED="\033[0;31m"
YELLOW="\033[0;33m"
RESET="\033[0m"

pass()
{
    echo -e "${GREEN}[PASS]${RESET} $1"
}

fail()
{
    echo -e "${RED}[FAIL]${RESET} $1"
    if [ -f "$LOG_FILE" ]; then
        echo -e "${YELLOW}--- server log ---${RESET}"
        tail -200 "$LOG_FILE"
    fi
    stop_server
    exit 1
}

stop_server()
{
    if [ -n "$SERVER_PID" ] && kill -0 "$SERVER_PID" 2>/dev/null; then
        kill "$SERVER_PID" 2>/dev/null || true
        wait "$SERVER_PID" 2>/dev/null || true
    fi
    SERVER_PID=""
}

server_is_alive()
{
    [ -n "$SERVER_PID" ] && kill -0 "$SERVER_PID" 2>/dev/null
}

wait_for_server()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import sys
import time

host = sys.argv[1]
port = int(sys.argv[2])
deadline = time.time() + 5
while time.time() < deadline:
    try:
        with socket.create_connection((host, port), timeout=0.2):
            raise SystemExit(0)
    except OSError:
        time.sleep(0.1)
raise SystemExit(1)
PY
}

trap stop_server EXIT INT TERM

make zappy_server >/dev/null || fail "server compilation failed"
pass "server compilation"

: > "$LOG_FILE"
"$SERVER" -p "$PORT" -x "$WIDTH" -y "$HEIGHT" -n team1 team2 -c "$AI_CLIENTS" -f "$FREQUENCY" \
    >"$LOG_FILE" 2>&1 &
SERVER_PID=$!

wait_for_server || fail "server did not start on port $PORT"
server_is_alive || fail "server exited during startup"
pass "server startup"

python3 ./tests/test_network_load.py \
    --host "$HOST" \
    --port "$PORT" \
    --width "$WIDTH" \
    --height "$HEIGHT" \
    --ai-clients "$AI_CLIENTS" \
    --gui-clients "$GUI_CLIENTS" \
    --commands "$COMMANDS" || fail "network load scenario failed"

sleep 0.3
server_is_alive || fail "server crashed after load scenario"
pass "server survived network load"

echo
pass "all network load tests passed"
