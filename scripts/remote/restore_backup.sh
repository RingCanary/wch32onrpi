#!/usr/bin/env bash
set -euo pipefail

CH32FUN_ROOT="${CH32FUN_ROOT:-$HOME/ch32fun}"
MINICHLINK="${CH32FUN_ROOT}/minichlink/minichlink"
HANDOFF_ROOT="$(cd "$(dirname "${BASH_SOURCE[0]}")/../.." && pwd)"

if [[ ! -x "$MINICHLINK" ]]; then
  echo "missing minichlink binary at $MINICHLINK" >&2
  exit 1
fi

backup_name="${1:-ch32v003_flash_20260222_113625.bin}"
if [[ ! "$backup_name" =~ ^[A-Za-z0-9._-]+$ ]]; then
  echo "backup name must be a plain filename" >&2
  exit 1
fi

image="${HANDOFF_ROOT}/codes/backups/${backup_name}"
if [[ ! -f "$image" ]]; then
  echo "backup image not found: $image" >&2
  exit 1
fi

"$MINICHLINK" -a -w "$image" flash
"$MINICHLINK" -b || true

echo "Restored backup image: $image"
