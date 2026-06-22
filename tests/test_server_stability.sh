#!/bin/bash

SERVER="./zappy_server"
HOST="127.0.0.1"
PORT="${ZAPPY_TEST_PORT:-4257}"
SERVER_PID=""
LOG_FILE="/tmp/zappy_server_stability_${PORT}.log"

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
        cat "$LOG_FILE"
    fi
    stop_server
    exit 1
}

stop_server()
{
    if [ -n "$SERVER_PID" ] && kill -0 "$SERVER_PID" 2>/dev/null; then
        kill "$SERVER_PID" 2>/dev/null
        wait "$SERVER_PID" 2>/dev/null
    fi
    SERVER_PID=""
}

server_is_alive()
{
    kill -0 "$SERVER_PID" 2>/dev/null
}

assert_server_alive()
{
    server_is_alive || fail "$1"
}

wait_for_server()
{
    local attempt=0

    while [ "$attempt" -lt 30 ]; do
        if nc -z "$HOST" "$PORT" 2>/dev/null; then
            return 0
        fi
        sleep 0.1
        attempt=$((attempt + 1))
    done
    return 1
}

build_server()
{
    make zappy_server >/dev/null || fail "server compilation failed"
    pass "server compilation"
}

start_server()
{
    : > "$LOG_FILE"
    "$SERVER" -p "$PORT" -x 10 -y 10 -n team1 team2 -c 5 -f 100 \
        >"$LOG_FILE" 2>&1 &
    SERVER_PID=$!

    wait_for_server || fail "server did not start on port $PORT"
    assert_server_alive "server exited during startup"
    pass "server startup"
}

test_normal_disconnect()
{
    printf "team1\nInventory\n" |
        timeout 2 nc -w 1 "$HOST" "$PORT" >/dev/null 2>&1

    sleep 0.1
    assert_server_alive "server crashed after normal client disconnect"
    pass "normal client disconnect"
}

test_abrupt_disconnect()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import struct
import sys

host = sys.argv[1]
port = int(sys.argv[2])

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((host, port))
sock.recv(1024)
sock.sendall(b"team1\n")
sock.setsockopt(
    socket.SOL_SOCKET,
    socket.SO_LINGER,
    struct.pack("ii", 1, 0)
)
sock.close()
PY

    sleep 0.2
    assert_server_alive "server crashed after TCP reset"
    pass "abrupt TCP reset"
}

test_partial_command()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import sys
import time

host = sys.argv[1]
port = int(sys.argv[2])

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.settimeout(2)
sock.connect((host, port))

data = sock.recv(1024)
if b"WELCOME\n" not in data:
    raise SystemExit(1)

sock.sendall(b"team")
time.sleep(0.05)
sock.sendall(b"1\nInven")
time.sleep(0.05)
sock.sendall(b"tory\n")
time.sleep(0.1)

response = b""
try:
    while True:
        part = sock.recv(4096)
        if not part:
            break
        response += part
        if b"[food " in response:
            break
except socket.timeout:
    pass

sock.close()

if b"10 10\n" not in response or b"[food " not in response:
    raise SystemExit(1)
PY

    [ "$?" -eq 0 ] || fail "server failed to process fragmented input"
    assert_server_alive "server crashed while processing fragmented input"
    pass "fragmented input handling"
}

test_multiple_clients()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import sys

host = sys.argv[1]
port = int(sys.argv[2])
clients = []

try:
    for _ in range(20):
        sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
        sock.settimeout(2)
        sock.connect((host, port))
        if b"WELCOME\n" not in sock.recv(1024):
            raise SystemExit(1)
        clients.append(sock)

    for index, sock in enumerate(clients):
        if index % 2 == 0:
            sock.sendall(b"GRAPHIC\n")
        else:
            sock.sendall(b"team1\n")

    for sock in clients:
        try:
            sock.recv(8192)
        except socket.timeout:
            pass
finally:
    for sock in clients:
        sock.close()
PY

    [ "$?" -eq 0 ] || fail "server failed with multiple clients"
    sleep 0.2
    assert_server_alive "server crashed after multiple clients disconnected"
    pass "multiple simultaneous clients"
}

test_rapid_reconnect()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import sys

host = sys.argv[1]
port = int(sys.argv[2])

for _ in range(100):
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(1)
    sock.connect((host, port))
    sock.recv(1024)
    sock.close()
PY

    [ "$?" -eq 0 ] || fail "rapid reconnect test failed"
    sleep 0.2
    assert_server_alive "server crashed during rapid reconnects"
    pass "100 rapid connect/disconnect cycles"
}

test_write_to_disconnected_client()
{
    python3 - "$HOST" "$PORT" <<'PY'
import socket
import struct
import sys
import time

host = sys.argv[1]
port = int(sys.argv[2])

sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
sock.connect((host, port))
sock.recv(1024)
sock.sendall(b"GRAPHIC\nmct\nmct\nmct\n")
sock.setsockopt(
    socket.SOL_SOCKET,
    socket.SO_LINGER,
    struct.pack("ii", 1, 0)
)
sock.close()
time.sleep(0.1)
PY

    sleep 0.2
    assert_server_alive "server crashed while writing to disconnected client"
    pass "write after client disconnect / SIGPIPE protection"
}

test_reconnect_after_errors()
{
    output=$(printf "GRAPHIC\nmsz\n" |
        timeout 2 nc -w 1 "$HOST" "$PORT" 2>/dev/null)

    echo "$output" | grep -q "WELCOME" ||
        fail "new client did not receive WELCOME after error tests"
    echo "$output" | grep -q "msz 10 10" ||
        fail "server did not answer after error tests"

    assert_server_alive "server died before final reconnect"
    pass "server remains usable after all error cases"
}

trap stop_server EXIT INT TERM

build_server
start_server
test_normal_disconnect
test_abrupt_disconnect
test_partial_command
test_multiple_clients
test_rapid_reconnect
test_write_to_disconnected_client
test_reconnect_after_errors

echo
echo -e "${GREEN}All KAN-36 server stability tests passed.${RESET}"
