#!/usr/bin/env bash
# TEMPORARY diagnosis: run the packaged game with graphics under a debugger and print
# where it stops. CI only, run as root in a disposable container.
# Usage: tools/crash-trace.sh <folder holding RealitySpike.sh>
set -u
export DEBIAN_FRONTEND=noninteractive
apt-get update -qq
apt-get install -y -qq mesa-vulkan-drivers xvfb gdb >/dev/null
BIN="$1/RealitySpike/Binaries/Linux/RealitySpike"
ls -l "$1/RealitySpike/Binaries/Linux/"
su ue4 -c "xvfb-run -a -s '-screen 0 1280x720x24' timeout 600 gdb -batch \
  -ex 'handle SIGPIPE nostop noprint' -ex run -ex 'echo == BACKTRACE\n' -ex 'bt 45' \
  -ex 'echo == INSTRUCTION\n' -ex 'x/3i \$pc' -ex 'info sharedlibrary vulkan|lvp' \
  --args '$BIN' RealitySpike -windowed -ResX=1280 -ResY=720 -AllowCPUDevices \
  -AllowSoftwareRendering -nosound -unattended -stdout -FullStdOutLogOutput" 2>&1 \
  | grep -aE -A60 "^== BACKTRACE|received signal" | head -90
