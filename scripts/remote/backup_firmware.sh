#!/usr/bin/env bash
set -euo pipefail

CH32FUN_ROOT="${CH32FUN_ROOT:-$HOME/ch32fun}"
MINICHLINK="${CH32FUN_ROOT}/minichlink/minichlink"

if [[ ! -x "$MINICHLINK" ]]; then
  echo "missing minichlink binary at $MINICHLINK" >&2
  exit 1
fi

out="${1:-$HOME/ch32fun/backups/ch32v003_flash_$(date -u +%Y%m%d_%H%M%S).bin}"
mkdir -p "$(dirname "$out")"

"$MINICHLINK" -a -r "$out" flash 0x4000

echo "Saved backup: $out"
