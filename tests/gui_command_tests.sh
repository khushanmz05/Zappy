#!/usr/bin/env bash

HOST="${1:-localhost}"
PORT="${2:-4242}"
PASS=0
FAIL=0

RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
NC='\033[0m'

pass() { echo -e "${GREEN}[PASS]${NC} $1"; PASS=$((PASS + 1)); }
fail() { echo -e "${RED}[FAIL]${NC} $1"; FAIL=$((FAIL + 1)); }
info() { echo -e "${YELLOW}[INFO]${NC} $1"; }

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

echo "=============================="
echo "  Zappy GUI Protocol Tests"
echo "  $HOST:$PORT"
echo "=============================="
echo

check_server

info "Testing msz..."
response=$(send_command "msz")
if echo "$response" | grep -q "^msz [0-9]* [0-9]*"; then
    pass "msz: got valid response -> $(echo "$response" | grep "^msz")"
else
    fail "msz: unexpected response -> $response"
fi

info "Testing mct..."
response=$(send_command "mct" 3)
if echo "$response" | grep -q "^bct"; then
    count=$(echo "$response" | grep -c "^bct")
    pass "mct: received $count bct responses"
else
    fail "mct: no bct responses -> $response"
fi

info "Testing bct 0 0..."
response=$(send_command "bct 0 0")
if echo "$response" | grep -q "^bct 0 0"; then
    pass "bct 0 0: got valid response -> $(echo "$response" | grep "^bct 0 0")"
else
    fail "bct 0 0: unexpected response -> $response"
fi

info "Testing tna..."
response=$(send_command "tna")
if echo "$response" | grep -q "^tna"; then
    teams=$(echo "$response" | grep "^tna" | awk '{print $2}' | tr '\n' ' ')
    pass "tna: teams found -> $teams"
else
    fail "tna: no team names -> $response"
fi

info "Testing sgt..."
response=$(send_command "sgt")
if echo "$response" | grep -q "^sgt [0-9]*"; then
    pass "sgt: got valid response -> $(echo "$response" | grep "^sgt")"
else
    fail "sgt: unexpected response -> $response"
fi

info "Testing sst 10..."
response=$(send_command "sst 10")
if echo "$response" | grep -q "^sst 10"; then
    pass "sst 10: time unit updated -> $(echo "$response" | grep "^sst")"
else
    fail "sst 10: unexpected response -> $response"
fi


info "Testing ppo #1 (requires AI player connected)..."
response=$(send_command "ppo #1")
if echo "$response" | grep -q "^ppo #1"; then
    pass "ppo #1: got valid response -> $(echo "$response" | grep "^ppo")"
elif echo "$response" | grep -q "^suc\|^sbp"; then
    info "ppo #1: no player #1 connected (suc/sbp received)"
else
    fail "ppo #1: unexpected response -> $response"
fi


info "Testing plv #1 (requires AI player connected)..."
response=$(send_command "plv #1")
if echo "$response" | grep -q "^plv #1"; then
    pass "plv #1: got valid response -> $(echo "$response" | grep "^plv")"
elif echo "$response" | grep -q "^suc\|^sbp"; then
    info "plv #1: no player #1 connected (suc/sbp received)"
else
    fail "plv #1: unexpected response -> $response"
fi


info "Testing pin #1 (requires AI player connected)..."
response=$(send_command "pin #1")
if echo "$response" | grep -q "^pin #1"; then
    pass "pin #1: got valid response -> $(echo "$response" | grep "^pin")"
elif echo "$response" | grep -q "^suc\|^sbp"; then
    info "pin #1: no player #1 connected (suc/sbp received)"
else
    fail "pin #1: unexpected response -> $response"
fi


info "Testing unknown command..."
response=$(send_command "zzzunknown")
if echo "$response" | grep -q "^suc"; then
    pass "unknown command: server returned suc as expected"
else
    fail "unknown command: expected suc -> $response"
fi

info "Testing bad parameters (bct with no args)..."
response=$(send_command "bct")
if echo "$response" | grep -q "^sbp\|^suc"; then
    pass "bct (no args): server returned sbp/suc as expected"
else
    fail "bct (no args): expected sbp -> $response"
fi

echo
echo "=============================="
echo -e "  ${GREEN}PASS: $PASS${NC}  |  ${RED}FAIL: $FAIL${NC}"
echo "=============================="

if [ "$FAIL" -gt 0 ]; then
    exit 1
fi
exit 0