#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/pi-env.sh"

pi_ssh_tty "bash \"\$HOME/${REMOTE_DIR}/scripts/remote/serial_screen.sh\""
