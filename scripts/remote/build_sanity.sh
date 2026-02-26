#!/usr/bin/env bash
set -euo pipefail

CH32FUN_ROOT="${CH32FUN_ROOT:-$HOME/ch32fun}"
EXAMPLES=(
  "led_uart_patterns"
  "uart_pd5_pd6_diag"
  "ws2812_6led_safe"
)

for ex in "${EXAMPLES[@]}"; do
  ex_dir="${CH32FUN_ROOT}/examples/${ex}"
  bin_target="${ex}.bin"
  echo "== build ${ex} =="
  if [[ ! -d "$ex_dir" ]]; then
    echo "missing example dir: ${ex_dir}" >&2
    exit 1
  fi
  (
    cd "$ex_dir"
    make clean >/dev/null
    make "$bin_target"
  )
done

echo "Build sanity passed."
