#!/usr/bin/env bash
set -euo pipefail

CH32FUN_ROOT="${CH32FUN_ROOT:-$HOME/ch32fun}"
EX_DIR="${CH32FUN_ROOT}/examples/ws2812_6led_safe"

if [[ ! -d "$EX_DIR" ]]; then
  echo "missing example dir: $EX_DIR" >&2
  exit 1
fi

(
  cd "$EX_DIR"
  make clean >/dev/null
  make flash
)

echo "Flashed ws2812_6led_safe (DIN=PC6, NR_LEDS=6, MAX_BRIGHTNESS=32)."
