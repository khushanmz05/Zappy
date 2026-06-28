# Zappy

> A network game where teams of AI players compete to be the first to elevate 6 members to the maximum level on the planet Trantor.

---

## Table of Contents

- [Overview](#overview)
- [Requirements](#requirements)
- [Build](#build)
- [How to Play](#how-to-play)
- [Controls](#controls)
- [Project Structure](#project-structure)
- [GUI Protocol](#gui-protocol)

---

## Overview

Zappy is a multi-binary network game consisting of three programs:

| Binary | Language | Role |
|---|---|---|
| `zappy_server` | C | Manages the world, resources, and game rules |
| `zappy_gui` | C++ / SFML | Visualizes the game world in real time |
| `zappy_ai` | Your choice | Autonomous AI client that drives a player |

The winning team is the first one where **at least 6 players reach level 5** through the elevation ritual.

---

## Requirements

- **GCC** or **G++** with C++17 support
- **SFML 2.x** (`libsfml-dev`)
- **Make**

Install dependencies on Ubuntu/Debian:

```bash
sudo apt install build-essential libsfml-dev
```

---

## Build

Build all three binaries at once:

```bash
make
```

Or build individually:

```bash
make zappy_server
make zappy_gui
make zappy_ai
```

Clean build files:

```bash
make fclean
make re
```

---

## How to Play

### Launcher (recommended)

The easiest way to start a full game. First make it executable:

```bash
chmod +x launch_game.sh
```

Then run it:

```bash
./launch_game.sh
```

The launcher will ask you for:
- Server port
- Map dimensions
- Game frequency
- Team names and number of AI players per team

It builds the project if needed, starts the server, GUI, and all AI clients automatically. Press `Ctrl+C` to stop everything.

Logs are saved to `logs/launcher/` for each process.

---

### Manual (advanced)

**1. Start the server:**

```bash
./zappy_server -p 4242 -x 10 -y 10 -n team1 team2 -c 2 -f 2
```

| Flag | Description |
|---|---|
| `-p port` | Port number |
| `-x width` | Map width |
| `-y height` | Map height |
| `-n name1 name2 ...` | Team names |
| `-c clientsNb` | Slots per team |
| `-f freq` | Game frequency (speed) |

**2. Start the GUI:**

```bash
./zappy_gui -p 4242 -h localhost
```

| Flag | Description |
|---|---|
| `-p port` | Server port |
| `-h machine` | Server hostname (default: localhost) |

**3. Start AI clients:**

```bash
./zappy_ai -p 4242 -n team1 -h localhost
./zappy_ai -p 4242 -n team2 -h localhost
```

| Flag | Description |
|---|---|
| `-p port` | Server port |
| `-n name` | Team name |
| `-h machine` | Server hostname (default: localhost) |

---

## Controls

### In-game

| Key | Action |
|---|---|
| `WASD` / Arrow keys | Move camera |
| Mouse wheel | Zoom in / out |
| `R` | Reset camera |
| `Tab` | Toggle debug panel |
| `Esc` | Close console |
| Left click | Select a player |

## Project Structure

```
.
├── ai/             # AI client source code
├── common/         # Shared data structures (World, Tile, Player, Egg, Team)
├── docs/           # Project documentation
├── gui/            # GUI source code
├── logs/           # Runtime logs (generated)
├── server/         # Server source code
├── tests/          # Test files
├── launch_game     # Launcher script
└── Makefile

```

---

## GUI Protocol

The GUI communicates with the server using a text-based protocol over TCP. When the GUI connects, it sends `GRAPHIC` to authenticate.

### Key messages received from server

| Message | Meaning |
|---|---|
| `msz X Y` | Map dimensions |
| `bct X Y q0..q6` | Tile resource content |
| `tna N` | Team name |
| `pnw #n X Y O L N` | New player connected |
| `ppo #n X Y O` | Player position update |
| `plv #n L` | Player level update |
| `pin #n X Y q0..q6` | Player inventory |
| `pdi #n` | Player death |
| `pic X Y L #n...` | Incantation started |
| `pie X Y R` | Incantation ended |
| `seg N` | End of game, team N wins |

### Resource colors

| Color | Resource |
|---|---|
| 🟡 Yellow | Food |
| 🔵 Light blue | Linemate |
| 🟢 Green | Deraumere |
| 🟣 Purple | Sibur |
| 🟠 Orange | Mendiane |
| 🩵 Cyan | Phiras |
| 🔴 Red | Thystame |

---

## Authors

- **GUI** — Khushan Kanakrai
- **Server** — Mark Charadnik & Alessandro Lunnard
- **AI** — Andrei Kocherzhinski

*EPITECH Project — YEP-400*