#!/usr/bin/env bash

set -u

SERVER="./zappy_server"
GUI="./zappy_gui"
AI="./zappy_ai"
HOST="localhost"
LOG_DIR="logs/launcher"

PIDS=()
CLEANED_UP=0

cleanup()
{
    if [ "$CLEANED_UP" -eq 1 ]; then
        return
    fi
    CLEANED_UP=1

    if [ "${#PIDS[@]}" -eq 0 ]; then
        return
    fi

    echo
    echo "Stopping Zappy processes..."
    for pid in "${PIDS[@]}"; do
        if kill -0 "$pid" 2>/dev/null; then
            kill "$pid" 2>/dev/null
        fi
    done
    wait 2>/dev/null
    echo "All processes stopped."
}

fail()
{
    echo "Error: $1" >&2
    exit 1
}

is_positive_integer()
{
    [[ "$1" =~ ^[1-9][0-9]*$ ]]
}

is_non_negative_integer()
{
    [[ "$1" =~ ^[0-9]+$ ]]
}

ask_value()
{
    local prompt="$1"
    local default="$2"
    local value=""

    read -r -p "$prompt [$default]: " value
    if [ -z "$value" ]; then
        value="$default"
    fi
    printf "%s" "$value"
}

check_binaries()
{
    if [ ! -x "$SERVER" ] || [ ! -x "$GUI" ] || [ ! -x "$AI" ]; then
        echo "Some binaries are missing. Building project..."
        make zappy_server zappy_gui zappy_ai || fail "build failed"
    fi
}

check_port()
{
    local port="$1"
    local answer=""

    if command -v ss >/dev/null 2>&1; then
        if ! ss -ltn 2>/dev/null | awk '{print $4}' |
            grep -Eq "(:|\])${port}$"; then
            return
        fi
    elif command -v lsof >/dev/null 2>&1; then
        if ! lsof -iTCP:"$port" -sTCP:LISTEN >/dev/null 2>&1; then
            return
        fi
    else
        return
    fi

    echo "Port $port is already in use."
    read -r -p "Kill the process using this port? [y/N]: " answer
    if [[ "$answer" =~ ^[Yy]$ ]]; then
        if command -v fuser >/dev/null 2>&1; then
            fuser -k "${port}/tcp" >/dev/null 2>&1 ||
                fail "could not free port $port"
            sleep 0.2
            return
        fi
        fail "fuser is not installed; free port $port manually"
    fi
    fail "port $port is already in use"
}

wait_for_server()
{
    local port="$1"
    local tries=0

    while [ "$tries" -lt 50 ]; do
        if ! kill -0 "${PIDS[0]}" 2>/dev/null; then
            return 1
        fi
        if command -v nc >/dev/null 2>&1; then
            if nc -z "$HOST" "$port" >/dev/null 2>&1; then
                return 0
            fi
        else
            sleep 1
            return 0
        fi
        sleep 0.1
        tries=$((tries + 1))
    done
    return 1
}

start_server()
{
    local port="$1"
    local width="$2"
    local height="$3"
    local slots="$4"
    local frequency="$5"
    shift 5
    local teams=("$@")

    echo "Starting server..."
    "$SERVER" -p "$port" -x "$width" -y "$height" \
        -n "${teams[@]}" -c "$slots" -f "$frequency" \
        >"$LOG_DIR/server.log" 2>&1 &
    PIDS+=("$!")

    wait_for_server "$port" ||
        fail "server failed to start. See $LOG_DIR/server.log"
}

start_gui()
{
    local port="$1"

    echo "Starting GUI..."
    PULSE_LATENCY_MSEC=800 "$GUI" -p "$port" -h "$HOST" \
        >"$LOG_DIR/gui.log" 2>&1 &
    PIDS+=("$!")
}

start_ai_players()
{
    local port="$1"
    shift
    local teams=("$@")
    local index=0

    for team in "${teams[@]}"; do
        local count="${TEAM_COUNTS[$index]}"
        local player=1

        while [ "$player" -le "$count" ]; do
            echo "Starting AI: team=$team player=$player"
            env -u ZAPPY_AI_AUTOSPAWN -u ZAPPY_AI_TEAMMATE \
                "$AI" -p "$port" -n "$team" -h "$HOST" \
                >"$LOG_DIR/ai_${team}_${player}.log" 2>&1 &
            PIDS+=("$!")
            player=$((player + 1))
        done
        index=$((index + 1))
    done
}

show_summary()
{
    local port="$1"
    local width="$2"
    local height="$3"
    local frequency="$4"
    local slots="$5"
    shift 5
    local teams=("$@")
    local index=0

    echo
    echo "Zappy game started"
    echo "Host:      $HOST"
    echo "Port:      $port"
    echo "Map:       ${width}x${height}"
    echo "Frequency: $frequency"
    echo "Slots:     $slots per team"
    echo "Teams:"
    for team in "${teams[@]}"; do
        echo "  - $team: ${TEAM_COUNTS[$index]} AI"
        index=$((index + 1))
    done
    echo
    echo "Logs: $LOG_DIR"
    echo "Press Ctrl+C to stop the whole game."
}

trap cleanup EXIT INT TERM

echo "=============================="
echo "       Zappy Launcher"
echo "  recommended: 2 teams, 6 AI/team, 6 slots, f=500"
echo "=============================="
echo

check_binaries

PORT=$(ask_value "Server port" "4242")
WIDTH=$(ask_value "Map width" "10")
HEIGHT=$(ask_value "Map height" "10")
FREQUENCY=$(ask_value "Game frequency" "500")
TEAM_NUMBER=$(ask_value "Number of teams" "2")

is_positive_integer "$PORT" || fail "port must be a positive integer"
is_positive_integer "$WIDTH" || fail "width must be a positive integer"
is_positive_integer "$HEIGHT" || fail "height must be a positive integer"
is_positive_integer "$FREQUENCY" || fail "frequency must be positive"
is_positive_integer "$TEAM_NUMBER" ||
    fail "number of teams must be positive"

TEAMS=()
TEAM_COUNTS=()
MAX_PLAYERS=0

for ((i = 1; i <= TEAM_NUMBER; i++)); do
    DEFAULT_TEAM="team${i}"
    TEAM_NAME=$(ask_value "Team $i name" "$DEFAULT_TEAM")
    PLAYER_COUNT=$(ask_value "AI players for $TEAM_NAME" "6")

    [ -n "$TEAM_NAME" ] || fail "team name cannot be empty"
    is_non_negative_integer "$PLAYER_COUNT" ||
        fail "AI count must be zero or greater"

    for existing in "${TEAMS[@]}"; do
        if [ "$existing" = "$TEAM_NAME" ]; then
            fail "team names must be unique"
        fi
    done

    TEAMS+=("$TEAM_NAME")
    TEAM_COUNTS+=("$PLAYER_COUNT")

    if [ "$PLAYER_COUNT" -gt "$MAX_PLAYERS" ]; then
        MAX_PLAYERS="$PLAYER_COUNT"
    fi
done

if [ "$MAX_PLAYERS" -lt 1 ]; then
    MAX_PLAYERS=1
fi

SLOTS=$(ask_value "Initial slots per team" "$MAX_PLAYERS")
is_positive_integer "$SLOTS" || fail "slots must be positive"

for count in "${TEAM_COUNTS[@]}"; do
    if [ "$count" -gt "$SLOTS" ]; then
        fail "AI count cannot exceed initial slots per team"
    fi
done

check_port "$PORT"
mkdir -p "$LOG_DIR"
rm -f "$LOG_DIR"/*.log

echo
start_server "$PORT" "$WIDTH" "$HEIGHT" "$SLOTS" "$FREQUENCY" "${TEAMS[@]}"
start_gui "$PORT"
sleep 0.3
start_ai_players "$PORT" "${TEAMS[@]}"
show_summary "$PORT" "$WIDTH" "$HEIGHT" "$FREQUENCY" "$SLOTS" "${TEAMS[@]}"

while true; do
    if ! kill -0 "${PIDS[0]}" 2>/dev/null; then
        fail "server stopped unexpectedly. See $LOG_DIR/server.log"
    fi
    sleep 1
done
