#!/usr/bin/env bash
# PLASMAadv v0.1.0 compile only. Writes the app-only bin (no bootloader / partitions merge). Never flashes or uploads.
set -euo pipefail
export PATH="/home/box/.local/bin:$PATH"
ROOT="$(cd "$(dirname "$0")" && pwd)"
FQBN="esp32:esp32:m5stack_cardputer"
LIBS="/workspace/plasma-cyd-remote/test-ble/libraries"   # ESP32-BLE-Gamepad 0.8.0 + NimBLE-Arduino 2.6.0 (PLASMAcyd set)
FLAGS="$(cat "$ROOT/../../mock/tour/sim_flags.txt") -I$ROOT/src/lvsrc/live"
OUT="${OUT:-/workspace/plasmaadv_fw/build}"
BIN="${BIN:-/workspace/bins/plasmaadv/PLASMAadv-v0.1.0-app.bin}"
mkdir -p "$OUT" "$(dirname "$BIN")" "$OUT/plasmaadv"
rm -rf "$OUT/plasmaadv"; mkdir -p "$OUT/plasmaadv"; cp -a "$ROOT/src/." "$OUT/plasmaadv/"   # arduino-cli needs the folder name = plasmaadv.ino
arduino-cli compile --fqbn "$FQBN" --libraries "$LIBS" \
  --library /home/box/Arduino/libraries/M5Cardputer --library /home/box/Arduino/libraries/M5Unified --library /home/box/Arduino/libraries/M5GFX \
  --build-property "compiler.cpp.extra_flags=$FLAGS" --output-dir "$OUT" "$OUT/plasmaadv"
cp -f "$OUT/plasmaadv.ino.bin" "$BIN"
ls -l "$BIN"; sha256sum "$BIN"
