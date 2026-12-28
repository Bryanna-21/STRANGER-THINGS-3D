#!/usr/bin/env bash
# TEMPORARY diagnosis: list the engine's Vulkan settings and find one that avoids the
# start-up crash. Prints setting names only. CI only, run as root.
# Usage: tools/crash-trace.sh <folder holding RealitySpike.sh>
set -u
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y -qq mesa-vulkan-drivers xvfb binutils >/dev/null
BIN="$1/RealitySpike/Binaries/Linux/RealitySpike"
strings -el "$BIN" | grep -E "^r\.Vulkan\.[A-Za-z0-9_.]+$" | sort -u > /tmp/cvars.txt
echo "== Vulkan setting names ($(wc -l < /tmp/cvars.txt))"
tr '\n' ' ' < /tmp/cvars.txt; echo

cat > /tmp/try.sh <<'INNER'
game="$1/RealitySpike.sh"; shift
"$game" -windowed -ResX=640 -ResY=360 -AllowCPUDevices -AllowSoftwareRendering -nosound \
  -unattended -stdout -FullStdOutLogOutput -SpikeBot=observer -SpikeSaveDir=/tmp/try "$@" > /tmp/try.log 2>&1 &
pid=$!
result="timed out"
for _ in $(seq 1 120); do
  if grep -aq "SPIKE: bot " /tmp/try.log; then sleep 20; kill -0 $pid 2>/dev/null && result="RUNS" || result="started, then died"; break; fi
  kill -0 $pid 2>/dev/null || { result="crashed"; break; }
  sleep 1
done
pkill -9 -P $pid 2>/dev/null; kill -9 $pid 2>/dev/null
echo "$result"
INNER
chmod a+rx /tmp/try.sh
try() { # label, engine arguments...
  local label="$1"; shift
  local out; out=$(su ue4 -c "xvfb-run -a -s '-screen 0 640x360x24' /tmp/try.sh '$GAME' $(printf "'%s' " "$@")" 2>/dev/null | tail -1)
  echo "TRY $label -> $out"
  su ue4 -c "grep -a -m1 'Using API Version' /tmp/try.log" 2>/dev/null | sed 's/.*LogVulkanRHI: /     /'
}
GAME="$1"
try "baseline"
for name in $(grep -iE "dynamic|renderpass|sync2|synchronization|apiversion|bindless" /tmp/cvars.txt); do
  try "$name=0" "-dpcvars=$name=0"
done
try "mobile preview (es31)" -featureleveles31
