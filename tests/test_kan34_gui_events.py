#!/usr/bin/env python3
import socket
import subprocess
import sys
import time

PORT = 4263


def receive(sock, delay=0.2):
    time.sleep(delay)
    sock.setblocking(False)
    data = b""
    while True:
        try:
            part = sock.recv(65536)
            if not part:
                break
            data += part
        except BlockingIOError:
            break
    sock.setblocking(True)
    return data.decode(errors="replace")


def connect_client():
    sock = socket.create_connection(("127.0.0.1", PORT))
    assert "WELCOME" in sock.recv(1024).decode()
    return sock


def main():
    server = subprocess.Popen([
        "./zappy_server", "-p", str(PORT), "-x", "5", "-y", "5",
        "-n", "team1", "-c", "3", "-f", "100"
    ], stdout=subprocess.PIPE, stderr=subprocess.PIPE, text=True)
    try:
        time.sleep(0.2)
        gui = connect_client()
        gui.sendall(b"GRAPHIC\n")
        receive(gui)
        ai = connect_client()
        ai.sendall(b"team1\n")
        receive(ai)
        assert "pnw #" in receive(gui)
        ai.sendall(b"Right\n")
        assert "ok" in receive(ai)
        assert "ppo #" in receive(gui)
        ai.sendall(b"Set food\n")
        assert "ok" in receive(ai)
        event = receive(gui)
        assert "pdr #" in event and "pin #" in event and "bct " in event
        ai.sendall(b"Take food\n")
        assert "ok" in receive(ai)
        event = receive(gui)
        assert "pgt #" in event and "pin #" in event and "bct " in event
        late_gui = connect_client()
        late_gui.sendall(b"GRAPHIC\n")
        event = receive(late_gui)
        assert "pnw #" in event and "pin #" in event
        print("All KAN-34 GUI event tests passed.")
    finally:
        server.terminate()
        try:
            stdout, stderr = server.communicate(timeout=2)
        except subprocess.TimeoutExpired:
            server.kill()
            stdout, stderr = server.communicate()

        if stdout:
            print("SERVER STDOUT:")
            print(stdout)
        if stderr:
            print("SERVER STDERR:", file=sys.stderr)
            print(stderr, file=sys.stderr)

if __name__ == "__main__":
    try:
        main()
    except Exception:
        import traceback

        print("KAN-34 test failed:", file=sys.stderr)
        traceback.print_exc()
        sys.exit(1)