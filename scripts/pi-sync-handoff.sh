#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/pi-env.sh"

HANDOFF_DIR="$(cd "${SCRIPT_DIR}/.." && pwd)"

tar -C "${HANDOFF_DIR}" -cf - . | pi_ssh "mkdir -p \"\$HOME/${REMOTE_DIR}\" && tar -C \"\$HOME/${REMOTE_DIR}\" -xf -"

echo "Synced ${HANDOFF_DIR} -> ${PI_USER}@${PI_HOST}:~/$(basename "${REMOTE_DIR}")"
