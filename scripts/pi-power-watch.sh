#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/pi-env.sh"

INTERVAL="${1:-2}"
if [[ ! "$INTERVAL" =~ ^[0-9]+$ ]]; then
  echo "Interval must be integer seconds." >&2
  exit 1
fi

pi_ssh_tty "bash \"\$HOME/${REMOTE_DIR}/scripts/remote/power_watch.sh\" \"${INTERVAL}\""
