#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
source "${SCRIPT_DIR}/pi-env.sh"

BACKUP_NAME="${1:-ch32v003_flash_20260222_113625.bin}"
if [[ ! "$BACKUP_NAME" =~ ^[A-Za-z0-9._-]+$ ]]; then
  echo "Backup name must be a plain filename." >&2
  exit 1
fi

pi_ssh "bash \"\$HOME/${REMOTE_DIR}/scripts/remote/restore_backup.sh\" \"${BACKUP_NAME}\""
