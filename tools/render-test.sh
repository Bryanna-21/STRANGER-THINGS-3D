#!/usr/bin/env bash
# Starts the packaged game with graphics on Mesa's software renderer and saves a
# picture of each reality. It shows that the game can draw, not how fast it is or
# how it looks on a real graphics card. Run as an ordinary user on a current Ubuntu
# with: mesa-vulkan-drivers vulkan-tools xvfb imagemagick
# Usage: tools/render-test.sh <folder holding RealitySpike.sh> <output folder>
set -u
GAME="$1/RealitySpike.sh"
OUT="$2"
mkdir -p "$OUT"

vulkaninfo 2>/dev/null | grep -E "deviceName|driverInfo|shaderImageInt64Atomics|^\s*apiVersion" | head -8

# Draws one reality with one renderer setting; returns non-zero if the game did
# not stay up long enough to be photographed.
shot() {
  local name="$1" role="$2" flag="$3" log="$OUT/$1.log"
  # A software renderer can take minutes over its first frames, so the engine's
  # one-minute hang detector is relaxed for this test only.
  xvfb-run -a -s "-screen 0 1280x720x24" bash -c '
    "$1" $6 "-dpcvars=g.TimeoutForBlockOnRenderFence=900000" -windowed -ResX=1280 -ResY=720 \
      -AllowCPUDevices -AllowSoftwareRendering -nosound -unattended -stdout -FullStdOutLogOutput \
      "-ExecCmds=t.MaxFPS 10,g.TimeoutForBlockOnRenderFence 900000" \
      "-SpikeSaveDir=$2/save-$3" "-SpikeBot=$4" > "$5" 2>&1 &
    pid=$!
    result=1
    for _ in $(seq 1 600); do
      if grep -aq "SPIKE: bot " "$5"; then result=0; break; fi
      kill -0 "$pid" 2>/dev/null || break
      sleep 1
    done
    if [ "$result" -eq 0 ]; then
      sleep 90   # let shaders and textures settle
      if kill -0 "$pid" 2>/dev/null; then import -window root -quality 70 "$2/$3.jpg" || result=1; else result=1; fi
    fi
    pkill -9 -P "$pid" 2>/dev/null; kill -9 "$pid" 2>/dev/null
    exit "$result"
  ' shot "$GAME" "$OUT" "$name" "$role" "$log" "$flag"
  local status=$?
  grep -aE "Using API Version|Using Device|ShaderPlatform|SPIKE:|not supported" "$log" | head -20
  if [ "$status" -ne 0 ]; then
    echo "-- crash report ($name ${flag:-default})"
    grep -aE -A30 "Fatal error!|=== Critical error|Assertion failed" "$log" | head -45
    echo "-- before the crash ($name ${flag:-default})"
    grep -aB25 -m1 -E "=== Critical error|Assertion failed|Fatal error!" "$log" | cut -c1-220
  fi
  return "$status"
}

# The renderer the game picks by itself first, then the two older paths, so one
# run shows which of them work.
CHOSEN=none
for flag in "" "-sm5" "-featureleveles31"; do
  if shot waking observer "$flag"; then
    echo "PASS: drew the game (waking, ${flag:-default renderer})"
    CHOSEN="$flag"
    break
  fi
  echo "FAIL: the game did not start with graphics (waking, ${flag:-default renderer})"
  tried="${flag:-default}"
  cp "$OUT/waking.log" "$OUT/waking-failed-${tried#-}.log" 2>/dev/null
done
[ "$CHOSEN" != none ] || exit 1
if shot echo wanderer "$CHOSEN"; then
  echo "PASS: drew the game (echo, ${CHOSEN:-default renderer})"
else
  echo "FAIL: the game did not start with graphics (echo, ${CHOSEN:-default renderer})"
  exit 1
fi
