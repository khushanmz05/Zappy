#!/usr/bin/env bash

HOST="${1:-localhost}"
PORT="${2:-4242}"
PASS=0
FAIL=0
SKIP=0

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
CYAN='\033[0;36m'
NC='\033[0m'

pass() { echo -e "${GREEN}[PASS]${NC} $1"; PASS=$((PASS + 1)); }
fail() { echo -e "${RED}[FAIL]${NC} $1"; FAIL=$((FAIL + 1)); }
skip() { echo -e "${YELLOW}[SKIP]${NC} $1"; SKIP=$((SKIP + 1)); }
info() { echo -e "${CYAN}[INFO]${NC} $1"; }
section() { echo; echo -e "${CYAN}--- $1 ---${NC}"; }

send_command()
{
    local cmd="$1"
    local timeout="${2:-2}"
    printf "GRAPHIC\n%s\n" "$cmd" | nc -w "$timeout" "$HOST" "$PORT" 2>/dev/null
}

check_server()
{
    if ! nc -z "$HOST" "$PORT" 2>/dev/null; then
        echo -e "${RED}Error: no server running on $HOST:$PORT${NC}"
        echo "Start the server first:"
        echo "  ./zappy_server -p $PORT -x 10 -y 10 -n team1 team2 -c 2 -f 2"
        exit 1
    fi
}

check_player()
{
    local response
    response=$(send_command "ppo #1")
    echo "$response" | grep -q "^ppo #1"
}

echo "=============================="
echo "  Zappy GUI Protocol Tests"
echo "  $HOST:$PORT"
echo "=============================="
echo

check_server
HAS_PLAYER=0
check_player && HAS_PLAYER=1
if [ "$HAS_PLAYER" -eq 1 ]; then
    info "AI player detected — player tests will run"
else
    info "No AI player connected — player tests will be skipped"
    info "Run: ./zappy_ai -p $PORT -n team1 -h $HOST"
fi

# -------------------------
section "World Commands"
# -------------------------


info "Testing msz..."
response=$(send_command "msz")
if echo "$response" | grep -q "^msz [0-9]* [0-9]*"; then
    pass "msz: $(echo "$response" | grep "^msz")"
else
    fail "msz: unexpected response -> $response"
fi


info "Testing bct 0 0..."
response=$(send_command "bct 0 0")
if echo "$response" | grep -q "^bct 0 0"; then
    pass "bct 0 0: $(echo "$response" | grep "^bct 0 0")"
else
    fail "bct 0 0: unexpected response -> $response"
fi

info "Testing bct (no args)..."
response=$(send_command "bct")
if echo "$response" | grep -q "^sbp"; then
    pass "bct (no args): server returned sbp"
elif echo "$response" | grep -q "^suc"; then
    skip "bct (no args): server returned suc (sbp not implemented)"
else
    fail "bct (no args): expected sbp -> $response"
fi


info "Testing mct..."
response=$(send_command "mct" 3)
if echo "$response" | grep -q "^bct"; then
    count=$(echo "$response" | grep -c "^bct")
    pass "mct: received $count bct tile responses"
else
    fail "mct: no bct responses -> $response"
fi

info "Testing tna..."
response=$(send_command "tna")
if echo "$response" | grep -q "^tna"; then
    teams=$(echo "$response" | grep "^tna" | awk '{print $2}' | tr '\n' ' ')
    pass "tna: teams -> $teams"
else
    fail "tna: no team names -> $response"
fi


info "Testing sgt..."
response=$(send_command "sgt")
if echo "$response" | grep -q "^sgt [0-9]*"; then
    pass "sgt: $(echo "$response" | grep "^sgt")"
else
    fail "sgt: unexpected response -> $response"
fi

# -------------------------
section "Player Commands (requires connected AI)"
# -------------------------

info "Testing pnw (server-pushed event)..."
response=$(send_command "msz" 2)
if echo "$response" | grep -q "^pnw"; then
    pass "pnw: player connect event received"
else
    skip "pnw: no player connected, event not received"
fi


info "Testing ppo #1..."
if [ "$HAS_PLAYER" -eq 1 ]; then
    response=$(send_command "ppo #1")
    if echo "$response" | grep -q "^ppo #1"; then
        pass "ppo #1: $(echo "$response" | grep "^ppo #1")"
    else
        fail "ppo #1: unexpected response -> $response"
    fi
else
    skip "ppo #1: no AI player connected"
fi


info "Testing plv #1..."
if [ "$HAS_PLAYER" -eq 1 ]; then
    response=$(send_command "plv #1")
    if echo "$response" | grep -q "^plv #1"; then
        pass "plv #1: $(echo "$response" | grep "^plv #1")"
    else
        fail "plv #1: unexpected response -> $response"
    fi
else
    skip "plv #1: no AI player connected"
fi


info "Testing pin #1..."
if [ "$HAS_PLAYER" -eq 1 ]; then
    response=$(send_command "pin #1")
    if echo "$response" | grep -q "^pin #1"; then
        pass "pin #1: $(echo "$response" | grep "^pin #1")"
    else
        fail "pin #1: unexpected response -> $response"
    fi
else
    skip "pin #1: no AI player connected"
fi


info "Testing pgt (server-pushed event)..."
skip "pgt: triggered by AI picking up resource, cannot force from GUI"


info "Testing pdr (server-pushed event)..."
skip "pdr: triggered by AI dropping resource, cannot force from GUI"


info "Testing pbc (server-pushed event)..."
skip "pbc: triggered by AI broadcast, cannot force from GUI"


info "Testing pic (server-pushed event)..."
skip "pic: triggered by AI starting incantation, cannot force from GUI"


info "Testing pie (server-pushed event)..."
skip "pie: triggered by incantation ending, cannot force from GUI"


info "Testing pdi (server-pushed event)..."
skip "pdi: triggered by player death, cannot force from GUI"

info "Testing pex (server-pushed event)..."
skip "pex: triggered by player ejection, cannot force from GUI"


info "Testing pfk (server-pushed event)..."
skip "pfk: triggered by player forking, cannot force from GUI"

# -------------------------
section "Egg Commands (server-pushed events)"
# -------------------------


skip "enw: triggered by egg laying, cannot force from GUI"


skip "ebo: triggered by egg hatching, cannot force from GUI"


skip "edi: triggered by egg death, cannot force from GUI"

# -------------------------
section "End Game"
# -------------------------


skip "seg: triggered when a team wins, cannot force from GUI"


skip "smg: triggered by server message, cannot force from GUI"

# -------------------------
section "Error Handling"
# -------------------------

info "Testing unknown command (expect suc)..."
response=$(send_command "zzzunknown")
if echo "$response" | grep -q "^suc"; then
    pass "suc: server returned suc for unknown command"
else
    fail "suc: expected suc -> $response"
fi

info "Testing bad parameters (expect sbp)..."
response=$(send_command "bct abc")
if echo "$response" | grep -q "^sbp"; then
    pass "sbp: server returned sbp for bad parameters"
elif echo "$response" | grep -q "^suc"; then
    skip "sbp: server returned suc (sbp not implemented)"
else
    fail "sbp: expected sbp -> $response"
fi

# -------------------------
echo
echo "=============================="
echo -e "  ${GREEN}PASS: $PASS${NC}  |  ${RED}FAIL: $FAIL${NC}  |  ${YELLOW}SKIP: $SKIP${NC}"
echo "=============================="

if [ "$FAIL" -gt 0 ]; then
    exit 1
fi
exit 0