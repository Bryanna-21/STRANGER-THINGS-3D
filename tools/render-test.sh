#!/usr/bin/env bash
# Starts the packaged game with graphics on a software renderer and saves a picture
# of each reality. It shows that the game can draw, not how fast it is or how it
# looks on a real graphics card. CI only: run as root in a disposable container.
# Usage: tools/render-test.sh <folder holding RealitySpike.sh> <output folder>
# RENDER_ARGS adds engine arguments, to narrow down a crash.
set -eu
GAME_DIR="$1"
OUT="$2"
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y -qq mesa-vulkan-drivers xvfb imagemagick ${RENDER_GDB:+gdb} >/dev/null
mkdir -p "$OUT"
chmod a+rwx "$OUT"

cat > /tmp/shot.sh <<'INNER'
game="$1/RealitySpike.sh"; out="$2"; name="$3"; role="$4"
# A software renderer can take minutes over its first frames, so the engine's
# one-minute hang detector is relaxed for this test.
if [ -n "${RENDER_GDB:-}" ]; then
  # TEMPORARY: name the code that fails.
  bin="$1/RealitySpike/Binaries/Linux/RealitySpike"
  timeout 900 gdb -batch -ex 'handle SIGPIPE nostop noprint' -ex run -ex 'echo == BACKTRACE\n' -ex 'bt 30' \
    --args "$bin" RealitySpike "-dpcvars=g.TimeoutForBlockOnRenderFence=900000" -windowed -ResX=1280 -ResY=720 \
    -AllowCPUDevices -AllowSoftwareRendering -nosound -unattended -stdout -FullStdOutLogOutput \
    "-ExecCmds=t.MaxFPS 10,g.TimeoutForBlockOnRenderFence 900000" 2>&1 | grep -aE -A32 "^== BACKTRACE|Assertion failed|not supported for" | head -50
  exit 0
fi
"$game" "-dpcvars=g.TimeoutForBlockOnRenderFence=900000${RENDER_CVARS:+,$RENDER_CVARS}" -windowed -ResX=1280 -ResY=720 -AllowCPUDevices -AllowSoftwareRendering \
  -nosound -unattended -stdout -FullStdOutLogOutput "-ExecCmds=t.MaxFPS 10,g.TimeoutForBlockOnRenderFence 900000" \
  "-SpikeSaveDir=/tmp/render-$name" "-SpikeBot=$role" ${RENDER_ARGS:-} > "$out/$name.log" 2>&1 &
pid=$!
result=1
for _ in $(seq 1 900); do
  if grep -aq "SPIKE: bot " "$out/$name.log"; then result=0; break; fi
  kill -0 "$pid" 2>/dev/null || break
  sleep 1
done
if [ "$result" -eq 0 ]; then
  sleep 90   # let shaders and textures settle on the slow renderer
  if kill -0 "$pid" 2>/dev/null; then import -window root -quality 70 "$out/$name.jpg"; else result=1; fi
fi
pkill -9 -P "$pid" 2>/dev/null; kill -9 "$pid" 2>/dev/null
exit "$result"
INNER
chmod a+rx /tmp/shot.sh

if [ -n "${RENDER_GDB:-}" ]; then
  su ue4 -c "RENDER_GDB=1 xvfb-run -a -s '-screen 0 1280x720x24' /tmp/shot.sh '$GAME_DIR' '$OUT' waking observer"
  exit 0
fi
FAILED=0
for pair in "waking observer" "echo wanderer"; do
  set -- $pair
  if su ue4 -c "RENDER_GDB='${RENDER_GDB:-}' RENDER_CVARS='${RENDER_CVARS:-}' RENDER_ARGS='${RENDER_ARGS:-}' xvfb-run -a -s '-screen 0 1280x720x24' /tmp/shot.sh '$GAME_DIR' '$OUT' $1 $2"; then
    echo "PASS: drew the game ($1)"
  else
    echo "FAIL: the game did not start with graphics ($1)"
    FAILED=1
  fi
  grep -aE "LogVulkanRHI|LogRHI|LogInit: (Warning|Error)|SPIKE:|Fatal|Error:|Assertion" "$OUT/$1.log" | head -60
  if [ "$FAILED" -ne 0 ]; then
    echo "-- crash report ($1)"
    grep -aE -A40 "Fatal error!|=== Critical error" "$OUT/$1.log" | head -90
    echo "-- last lines before the crash ($1)"
    grep -aB15 -m1 "Signal [0-9]* caught" "$OUT/$1.log"
  fi
done
exit "$FAILED"
