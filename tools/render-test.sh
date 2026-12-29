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

FAILED=0
for pair in "waking observer" "echo wanderer"; do
  set -- $pair
  name="$1"; role="$2"; log="$OUT/$name.log"
  # A software renderer can take minutes over its first frames, so the engine's
  # one-minute hang detector is relaxed for this test only.
  xvfb-run -a -s "-screen 0 1280x720x24" bash -c '
    "$1" "-dpcvars=g.TimeoutForBlockOnRenderFence=900000" -windowed -ResX=1280 -ResY=720 \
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
  ' shot "$GAME" "$OUT" "$name" "$role" "$log"
  if [ $? -eq 0 ]; then
    echo "PASS: drew the game ($name)"
  else
    echo "FAIL: the game did not start with graphics ($name)"
    FAILED=1
    echo "-- crash report ($name)"
    grep -aE -A20 "Fatal error!|=== Critical error|Assertion failed" "$log" | head -40
    echo "-- last lines ($name)"
    tail -15 "$log"
  fi
  grep -aE "Using API Version|Using Device|LogRHI: .*(SM5|SM6|ES3)|ShaderPlatform|SPIKE:|not supported" "$log" | head -20
done
exit "$FAILED"
