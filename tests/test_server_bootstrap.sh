#!/bin/bash

SERVER="./zappy_server"
HOST="127.0.0.1"
PORT="${ZAPPY_TEST_PORT:-4261}"
PID=""
LOG="/tmp/zappy_bootstrap_${PORT}.log"

pass() { printf '\033[0;32m[PASS]\033[0m %s\n' "$1"; }
fail() { printf '\033[0;31m[FAIL]\033[0m %s\n' "$1"; cat "$LOG"; exit 84; }
stop_server()
{
    if [ -n "$PID" ] && kill -0 "$PID" 2>/dev/null; then
        kill "$PID" 2>/dev/null
        wait "$PID" 2>/dev/null
    fi
}

trap stop_server EXIT INT TERM
make zappy_server >/dev/null || fail "server compilation"
pass "server compilation"

"$SERVER" -p "$PORT" -x 10 -y 10 -n team1 team2 -c 2 -f 100 \
    >"$LOG" 2>&1 &
PID=$!

python3 - "$HOST" "$PORT" <<'PY' || fail "server startup and protocol"
import socket
import sys
import time

host = sys.argv[1]
port = int(sys.argv[2])

for _ in range(50):
    try:
        probe = socket.create_connection((host, port), timeout=0.1)
        probe.close()
        break
    except OSError:
        time.sleep(0.05)
else:
    raise AssertionError("server did not start")


def recv_until(sock, required, timeout=3.0):
    sock.settimeout(0.2)
    end = time.monotonic() + timeout
    data = b""
    while time.monotonic() < end:
        try:
            chunk = sock.recv(65536)
            if not chunk:
                break
            data += chunk
            if all(value in data for value in required):
                break
        except socket.timeout:
            pass
    return data


def connect():
    sock = socket.create_connection((host, port), timeout=2)
    data = recv_until(sock, [b"WELCOME\n"])
    assert b"WELCOME\n" in data, data
    return sock


def ai(team, slots):
    sock = connect()
    sock.sendall((team + "\n").encode())
    expected = f"{slots}\n".encode()
    data = recv_until(sock, [expected, b"10 10\n"])
    assert expected in data, data
    assert b"10 10\n" in data, data
    return sock

first = ai("team1", 1)
second = ai("team1", 0)

third = connect()
third.sendall(b"team1\n")
data = recv_until(third, [b"ko\n"])
assert b"ko\n" in data, data
third.close()

wrong = connect()
wrong.sendall(b"invalid\n")
data = recv_until(wrong, [b"ko\n"])
assert b"ko\n" in data, data
wrong.close()

gui = connect()
gui.sendall(b"GRAPHIC\n")
data = recv_until(gui, [b"msz 10 10\n", b"tna team1\n",
    b"tna team2\n", b"bct 9 9 "], 4.0)
for expected in (b"msz 10 10\n", b"tna team1\n", b"tna team2\n",
        b"bct 0 0 ", b"bct 9 9 "):
    assert expected in data, expected

gui.sendall(b"msz\nbct -1 0\nunknown\nsgt\n")
data = recv_until(gui,
    [b"msz 10 10\n", b"sbp\n", b"suc\n", b"sgt 100\n"])
for expected in (b"msz 10 10\n", b"sbp\n", b"suc\n", b"sgt 100\n"):
    assert expected in data, data

gui.close()
second.close()
time.sleep(0.2)
first.sendall(b"Connect_nbr\n")
data = recv_until(first, [b"1\n"])
assert b"1\n" in data, data

replacement = ai("team1", 0)
replacement.close()
first.close()
PY

pass "AI handshake and team capacity"
pass "invalid team rejection"
pass "GUI bootstrap and commands"
pass "slot release after disconnect"
printf '\033[0;32mAll server bootstrap tests passed.\033[0m\n'
