#!/usr/bin/env python3
import argparse
import random
import socket
import sys
import threading
import time

RESOURCE_NAMES = [
    "food",
    "linemate",
    "deraumere",
    "sibur",
    "mendiane",
    "phiras",
    "thystame",
]

GUI_ASYNC_PREFIXES = (
    "msz ",
    "bct ",
    "mct ",
    "tna ",
    "pnw ",
    "ppo ",
    "plv ",
    "pin ",
    "pex ",
    "pbc ",
    "pic ",
    "pie ",
    "pfk ",
    "pdr ",
    "pgt ",
    "pdi ",
    "enw ",
    "ebo ",
    "edi ",
    "seg ",
    "smg ",
    "sgt ",
    "sst ",
    "suc",
    "sbp",
)


class LineSocket:
    def __init__(self, sock):
        self.sock = sock
        self.buffer = b""

    def send_line(self, line):
        self.sock.sendall((line + "\n").encode())

    def read_line(self, timeout=2.0):
        self.sock.settimeout(timeout)
        while b"\n" not in self.buffer:
            data = self.sock.recv(4096)
            if not data:
                raise RuntimeError("connection closed")
            self.buffer += data
        line, self.buffer = self.buffer.split(b"\n", 1)
        return line.decode(errors="replace")

    def drain_pending(self, timeout=0.2):
        old_timeout = self.sock.gettimeout()
        self.sock.settimeout(timeout)
        try:
            while True:
                try:
                    self.read_line(timeout)
                except socket.timeout:
                    break
        finally:
            self.sock.settimeout(old_timeout)

    def read_until_prefix(self, prefix, timeout=3.0):
        deadline = time.time() + timeout
        while time.time() < deadline:
            line = self.read_line(max(0.05, deadline - time.time()))
            if line.startswith(prefix):
                return line
        raise RuntimeError(f"timeout waiting for {prefix!r}")

    def read_until_any_prefix(self, prefixes, timeout=3.0):
        deadline = time.time() + timeout
        while time.time() < deadline:
            line = self.read_line(max(0.05, deadline - time.time()))
            if any(line.startswith(prefix) for prefix in prefixes):
                return line
        raise RuntimeError("timeout waiting for GUI response")

    def read_command_response(self, expected, timeout=3.0):
        deadline = time.time() + timeout
        messages = []

        while time.time() < deadline:
            line = self.read_line(max(0.05, deadline - time.time()))

            if line.startswith("message "):
                messages.append(line)
                continue
            if line in ("dead", "Elevation underway"):
                messages.append(line)
                continue
            if line.startswith("Current level:"):
                messages.append(line)
                continue
            if expected == "data" and line.startswith("["):
                return line, messages
            if expected == "okko" and line in ("ok", "ko"):
                return line, messages
            if expected == "number" and line.strip().isdigit():
                return line, messages
            if expected == "any":
                return line, messages

            messages.append(line)

        raise RuntimeError("timeout waiting for response")


def connect_ai(host, port, team, timeout=3.0):
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(timeout)
    sock.connect((host, port))

    conn = LineSocket(sock)
    welcome = conn.read_line(timeout)

    if welcome != "WELCOME":
        raise RuntimeError(f"expected WELCOME, got {welcome!r}")

    conn.send_line(team)

    slots = conn.read_line(timeout)
    size = conn.read_line(timeout)

    if not size or " " not in size:
        raise RuntimeError(f"bad map size line: {size!r}")

    return conn, slots, size


def connect_gui(host, port, timeout=3.0):
    sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
    sock.settimeout(timeout)
    sock.connect((host, port))

    conn = LineSocket(sock)
    welcome = conn.read_line(timeout)

    if welcome != "WELCOME":
        raise RuntimeError(f"expected WELCOME, got {welcome!r}")

    conn.send_line("GRAPHIC")
    conn.drain_pending(0.2)

    return conn


def ai_worker(index, host, port, team, commands_per_client, errors):
    try:
        conn, _, _ = connect_ai(host, port, team)
        rng = random.Random(index * 7919 + int(time.time()))

        for step in range(commands_per_client):
            action = step % 12

            if action == 0:
                conn.send_line("Inventory")
                conn.read_command_response("data")
            elif action == 1:
                conn.send_line("Look")
                conn.read_command_response("data")
            elif action == 2:
                conn.send_line("Connect_nbr")
                conn.read_command_response("number")
            elif action == 3:
                conn.send_line(
                    "Broadcast load_test client=%d step=%d" % (index, step)
                )
                conn.read_command_response("okko")
            elif action == 4:
                conn.send_line("Take " + rng.choice(RESOURCE_NAMES))
                conn.read_command_response("okko")
            elif action == 5:
                conn.send_line("Set " + rng.choice(RESOURCE_NAMES))
                conn.read_command_response("okko")
            elif action in (6, 7, 8):
                conn.send_line("Forward")
                conn.read_command_response("okko")
            elif action == 9:
                conn.send_line("Left")
                conn.read_command_response("okko")
            else:
                conn.send_line("Right")
                conn.read_command_response("okko")

        conn.sock.close()

    except Exception as exc:
        errors.append(f"AI {index} ({team}) failed: {exc}")


def gui_worker(index, host, port, commands_per_client, width, height, errors):
    try:
        conn = connect_gui(host, port)
        rng = random.Random(index * 3571 + int(time.time()))

        for step in range(commands_per_client):
            action = step % 6

            if action == 0:
                conn.send_line("msz")
            elif action == 1:
                conn.send_line("tna")
            elif action == 2:
                conn.send_line("mct")
            elif action == 3:
                x = rng.randrange(width)
                y = rng.randrange(height)
                conn.send_line(f"bct {x} {y}")
            elif action == 4:
                conn.send_line("sgt")
            else:
                conn.send_line("sst 100")

            # GUI is event-based. Drain whatever the server sends,
            # but do not require a specific response in load test.
            conn.drain_pending(0.03)

        conn.drain_pending(0.2)
        conn.sock.close()

    except Exception as exc:
        errors.append(f"GUI {index} failed: {exc}")

def main():
    parser = argparse.ArgumentParser(description="Zappy network load test")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, required=True)
    parser.add_argument("--ai-clients", type=int, default=30)
    parser.add_argument("--gui-clients", type=int, default=4)
    parser.add_argument("--commands", type=int, default=60)
    parser.add_argument("--width", type=int, default=20)
    parser.add_argument("--height", type=int, default=20)
    args = parser.parse_args()

    errors = []
    threads = []

    for index in range(args.ai_clients):
        team = "team1" if index % 2 == 0 else "team2"
        thread = threading.Thread(
            target=ai_worker,
            args=(index, args.host, args.port, team, args.commands, errors),
            daemon=True,
        )
        threads.append(thread)

    for index in range(args.gui_clients):
        thread = threading.Thread(
            target=gui_worker,
            args=(
                index,
                args.host,
                args.port,
                args.commands,
                args.width,
                args.height,
                errors,
            ),
            daemon=True,
        )
        threads.append(thread)

    start = time.time()

    for thread in threads:
        thread.start()
        time.sleep(0.01)

    timeout = max(20.0, args.commands * 0.25)

    for thread in threads:
        remaining = timeout - (time.time() - start)
        thread.join(max(0.1, remaining))

    stuck = [thread for thread in threads if thread.is_alive()]

    if stuck:
        errors.append(f"{len(stuck)} client thread(s) did not finish")

    if errors:
        print("[FAIL] network load test failed", file=sys.stderr)
        for error in errors[:20]:
            print(" - " + error, file=sys.stderr)
        if len(errors) > 20:
            print(f" - ... {len(errors) - 20} more error(s)", file=sys.stderr)
        return 1

    total_commands = (args.ai_clients + args.gui_clients) * args.commands
    print(f"[PASS] network load test: {len(threads)} clients, {total_commands} commands")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())