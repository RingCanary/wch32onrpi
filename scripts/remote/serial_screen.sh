#!/usr/bin/env bash
set -euo pipefail

BAUD="${BAUD:-115200}"

find_port() {
  if compgen -G "/dev/serial/by-id/*" >/dev/null; then
    ls /dev/serial/by-id/* 2>/dev/null | head -n 1
    return 0
  fi
  if compgen -G "/dev/ttyACM*" >/dev/null; then
    ls /dev/ttyACM* 2>/dev/null | head -n 1
    return 0
  fi
  return 1
}

PORT="${1:-}"
if [[ -z "$PORT" ]]; then
  PORT="$(find_port || true)"
fi

if [[ -z "$PORT" ]]; then
  echo "No serial port found. Reconnect CH-Link and retry." >&2
  exit 1
fi

echo "Opening screen on ${PORT} @ ${BAUD}"
exec screen "$PORT" "$BAUD"
