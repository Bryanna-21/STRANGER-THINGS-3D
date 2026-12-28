#!/usr/bin/env bash
# Headless multiplayer test of a packaged build on one machine (loopback).
# Usage: tools/net-test.sh <game launcher> [log folder]
# Phase 1: host + 3 clients finish the region, a 5th player is refused.
# Phase 2: the host restarts, loads the save, and a joining client receives it.
# Phase 3: four players again with added latency and packet loss; a switch must
#          show at once, and a switch the host refuses must be undone.
# Phase 4: a player's game is killed and rejoins a full session.
# Phase 5: the host is killed; a client is told why and can recover the session.
set -u
GAME="${1:?usage: net-test.sh <game launcher> [log folder]}"
LOGS="${2:-$(mktemp -d)}"
LIMIT="${NET_TEST_TIMEOUT:-300}"
mkdir -p "$LOGS"
PIDS=()
declare -A PID_OF
FAILED=0
EXTRA=()   # arguments given to every player in the current phase

start() { # name, url, extra args...
  local name="$1" url="$2"; shift 2
  # A player restarted under the same name keeps the same save folder and identity.
  local save="${name%_again}"
  save="${save%_lost}"
  mkdir -p "$LOGS/save-$save"
  "$GAME" "$url" -nullrhi -nosound -unattended -stdout -FullStdOutLogOutput \
    "-ExecCmds=t.MaxFPS 30" "-SpikeSaveDir=$LOGS/save-$save" "${EXTRA[@]}" "$@" > "$LOGS/$name.log" 2>&1 &
  PIDS+=($!)
  PID_OF[$name]=$!
}
crash() { # name: kill without any chance to say goodbye
  local p="${PID_OF[$1]:?unknown player}"
  pkill -9 -P "$p" 2>/dev/null
  kill -9 "$p" 2>/dev/null
}
stop_all() {
  for p in "${PIDS[@]:-}"; do [ -n "$p" ] && { pkill -P "$p" 2>/dev/null; kill "$p" 2>/dev/null; }; done
  sleep 3
  for p in "${PIDS[@]:-}"; do [ -n "$p" ] && kill -9 "$p" 2>/dev/null; done
  PIDS=()
}
trap stop_all EXIT

expect() { # name, pattern, description
  local end=$((SECONDS + LIMIT))
  until grep -aqE "$2" "$LOGS/$1.log" 2>/dev/null; do
    # After the first failure, do not wait the full limit for the rest.
    if [ "$SECONDS" -ge "$end" ]; then echo "FAIL: $3"; FAILED=1; LIMIT=5; return 1; fi
    sleep 1
  done
  echo "PASS: $3"
}

echo "== Phase 1: four players"
start host "/Engine/Maps/Entry?listen?fresh" -SpikeBot=follower -SpikeLane=-300
expect host "SPIKE: bot " "host started and has a character"
start operator 127.0.0.1 -SpikeBot=operator -SpikeLane=-100
start follower1 127.0.0.1 -SpikeBot=follower -SpikeLane=100
start follower2 127.0.0.1 -SpikeBot=follower -SpikeLane=300
for n in host operator follower1 follower2; do expect $n "SPIKE: bot .* seen=4 " "$n sees four players"; done
expect host "SPIKE: action 0 done, flags=1" "server accepted the Echo-side action"
expect host "SPIKE: action 1 done, flags=3" "server accepted the Waking-side action"
for n in host operator follower1 follower2; do expect $n "SPIKE: bot .* flags=3 complete=1 " "$n received completion"; done
start fifth 127.0.0.1 -SpikeBot=observer
expect host "SPIKE: rejected a join, session full" "server refused a fifth player"
expect fifth "SPIKE: notice 'Session is full" "fifth player is shown why"
sleep 5
# A refused client falls back to its own local game, so it has a character there.
# What must never happen is that it shares a world with anyone.
if grep -aqE "SPIKE: bot .* seen=([2-9]|[1-9][0-9]) " "$LOGS/fifth.log"; then echo "FAIL: fifth player joined the session"; FAILED=1; else echo "PASS: fifth player never joined the session"; fi
echo "::group::fifth player connection log"
grep -aE "SPIKE:|LogNet|LoadMap|[Ff]ull|Failure" "$LOGS/fifth.log" | head -80
echo "::endgroup::"
stop_all

echo "== Phase 2: restart from save"
start host_again "/Engine/Maps/Entry?listen" -SpikeBot=observer
expect host_again "SPIKE: save load ok, flags=3" "host loaded the save"
start late 127.0.0.1 -SpikeBot=observer
expect late "SPIKE: bot .* seen=2 echo=0 flags=3 " "joining client received the saved progress"
stop_all

echo "== Phase 3: 100 ms each way, 2% packet loss"
EXTRA=(-PktLag=100 -PktLoss=2)
start lag_host "/Engine/Maps/Entry?listen?fresh" -SpikeBot=follower -SpikeLane=-300
expect lag_host "SPIKE: bot " "host started"
start lag_operator 127.0.0.1 -SpikeBot=operator -SpikeLane=-100
start lag_follower1 127.0.0.1 -SpikeBot=follower -SpikeLane=100
start lag_follower2 127.0.0.1 -SpikeBot=follower -SpikeLane=300
for n in lag_host lag_operator lag_follower1 lag_follower2; do expect $n "SPIKE: bot .* flags=3 complete=1 " "$n finished under lag"; done
expect lag_operator "ping=(1[5-9][0-9]|[2-9][0-9][0-9]|[0-9]{4,})" "the added latency was really applied"
grep -ahE "SPIKE: bot shift took" "$LOGS/lag_operator.log" | sed 's/.*SPIKE: /   measured: /'
# The switch must show on the player's own device without waiting for the host.
if grep -aE "SPIKE: bot shift took" "$LOGS/lag_operator.log" | awk '{ for (i = 1; i < NF; i++) if ($i == "took") { n++; if ($(i+1) + 0 >= 100) slow = 1 } } END { exit !(n >= 2 && !slow) }'; then
  echo "PASS: both switches took under 100 ms on the player's device"
else
  echo "FAIL: a switch waited for the network, or was not measured"; FAILED=1
fi
expect lag_host "SPIKE: .* shifted to Echo" "host applied the client's switch to Echo"
expect lag_host "SPIKE: .* shifted to Waking" "host applied the client's switch back"
grep -a "SPIKE: bot " "$LOGS/lag_operator.log" | tail -1 | sed 's/.*ping=/   operator finished with ping=/'
stop_all

echo "== Phase 3b: the host refuses a switch"
start deny_host "/Engine/Maps/Entry?listen?fresh" -SpikeBot=observer
expect deny_host "SPIKE: bot " "host started"
start cheater 127.0.0.1 -SpikeBot=cheater
expect deny_host "SPIKE: refused a shift" "host refused a switch into the lake"
expect cheater "SPIKE: shift refused by host" "client was told"
expect cheater "SPIKE: bot role=cheater step=3 .* echo=1 " "client went back to the Echo Realm"
if grep -aq "shifted to Waking" "$LOGS/deny_host.log"; then echo "FAIL: host applied the refused switch"; FAILED=1; else echo "PASS: host never applied it"; fi
stop_all
EXTRA=()

echo "== Phase 4: a player crashes and rejoins a full session"
start re_host "/Engine/Maps/Entry?listen?fresh" -SpikeBot=observer
expect re_host "SPIKE: bot " "host started"
start wanderer 127.0.0.1 -SpikeBot=wanderer
start re_other1 127.0.0.1 -SpikeBot=observer
start re_other2 127.0.0.1 -SpikeBot=observer
expect re_host "SPIKE: bot .* seen=4 " "session is full"
expect wanderer "SPIKE: bot role=wanderer step=2 " "the player moved away in the Echo Realm"
sleep 2
crash wanderer
start wanderer_again 127.0.0.1 -SpikeBot=observer
expect re_host "SPIKE: replaced a stale connection" "host dropped the dead connection"
expect wanderer_again "SPIKE: bot .* seen=4 echo=1 .* pos=(4[4-9][0-9]|5[0-6][0-9]),(1[4-9][0-9]|2[0-6][0-9])," "player is back where they were, in the Echo Realm"
if grep -aq "Session is full" "$LOGS/wanderer_again.log"; then echo "FAIL: returning player was refused"; FAILED=1; else echo "PASS: returning player was not refused"; fi
stop_all

echo "== Phase 5: the host crashes"
start host_lost "/Engine/Maps/Entry?listen" -SpikeBot=observer
expect host_lost "SPIKE: save load ok, flags=3" "host has progress"
start survivor 127.0.0.1 -SpikeBot=observer
expect survivor "SPIKE: bot .* seen=2 echo=0 flags=3 " "client joined and has the progress"
sleep 3
crash host_lost
expect survivor "SPIKE: notice 'Lost connection to the host" "client is shown why"
expect survivor "SPIKE: recovered session, flags=3" "client recovered the session's progress"
if [ -e "$LOGS/save-survivor/spike.sav" ]; then echo "FAIL: the client's own save was written"; FAILED=1; else echo "PASS: the client's own save was left alone"; fi
stop_all

for f in "$LOGS"/*.log; do
  echo "::group::$(basename "$f")"
  grep -aE "SPIKE:|Fatal|Error:|[Ss]ession is full" "$f" | tail -60
  [ "$FAILED" -ne 0 ] && tail -40 "$f"
  echo "::endgroup::"
done
if [ "$FAILED" -eq 0 ]; then echo "NET TEST PASSED"; else echo "NET TEST FAILED"; fi
exit "$FAILED"
