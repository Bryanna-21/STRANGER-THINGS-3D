#!/usr/bin/env bash
# Headless multiplayer test of a packaged build on one machine (loopback).
# Usage: tools/net-test.sh <game launcher> [log folder]
# Phase 1: host + 3 clients finish the region, a 5th player is refused.
# Phase 2: the host restarts, loads the save, and a joining client receives it.
set -u
GAME="${1:?usage: net-test.sh <game launcher> [log folder]}"
LOGS="${2:-$(mktemp -d)}"
LIMIT="${NET_TEST_TIMEOUT:-300}"
mkdir -p "$LOGS"
PIDS=()
FAILED=0

start() { # name, url, extra args...
  local name="$1" url="$2"; shift 2
  "$GAME" "$url" -nullrhi -nosound -unattended -stdout -FullStdOutLogOutput \
    "-ExecCmds=t.MaxFPS 30" "$@" > "$LOGS/$name.log" 2>&1 &
  PIDS+=($!)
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
expect fifth "Session is full" "fifth player was told why"
sleep 5
# A refused client falls back to its own local game, so it has a character there.
# What must never happen is that it shares a world with anyone.
if grep -aqE "SPIKE: bot .* seen=([2-9]|[1-9][0-9]) " "$LOGS/fifth.log"; then echo "FAIL: fifth player joined the session"; FAILED=1; else echo "PASS: fifth player never joined the session"; fi
echo "::group::fifth player connection log"
grep -aE "SPIKE:|LogNet|LoadMap|[Ff]ull|Failure" "$LOGS/fifth.log" | head -80
echo "::endgroup::"
stop_all

echo "== Phase 2: restart from save"
start host2 "/Engine/Maps/Entry?listen" -SpikeBot=observer
expect host2 "SPIKE: save load ok, flags=3" "host loaded the save"
start late 127.0.0.1 -SpikeBot=observer
expect late "SPIKE: bot .* seen=2 echo=0 flags=3 " "joining client received the saved progress"
stop_all

for f in "$LOGS"/*.log; do
  echo "::group::$(basename "$f")"
  grep -aE "SPIKE:|Fatal|Error:|[Ss]ession is full" "$f" | tail -60
  [ "$FAILED" -ne 0 ] && tail -40 "$f"
  echo "::endgroup::"
done
if [ "$FAILED" -eq 0 ]; then echo "NET TEST PASSED"; else echo "NET TEST FAILED"; fi
exit "$FAILED"
