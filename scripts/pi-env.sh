#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
ENV_FILE="${PI_ENV_FILE:-${SCRIPT_DIR}/../.env}"

if [[ -f "$ENV_FILE" ]]; then
  # shellcheck disable=SC1090
  source "$ENV_FILE"
fi

PI_HOST="${PI_HOST:-}"
PI_USER="${PI_USER:-}"
PI_KEY="${PI_KEY:-}"
REMOTE_DIR="${REMOTE_DIR:-wch32-dev-handoff}"

missing=()
for v in PI_HOST PI_USER PI_KEY; do
  [[ -n "${!v:-}" ]] || missing+=("$v")
done

if (( ${#missing[@]} > 0 )); then
  echo "Missing required environment variables in ${ENV_FILE}: ${missing[*]}" >&2
  echo "Copy .env.example to .env and fill values, or export the vars before running." >&2
  exit 1
fi

if [[ ! -f "$PI_KEY" ]]; then
  echo "PI_KEY file not found: $PI_KEY" >&2
  exit 1
fi

SSH_COMMON_OPTS=(-o BatchMode=yes -o IdentitiesOnly=yes -i "$PI_KEY")

pi_ssh() {
  ssh "${SSH_COMMON_OPTS[@]}" "${PI_USER}@${PI_HOST}" "$@"
}

pi_ssh_tty() {
  ssh -t "${SSH_COMMON_OPTS[@]}" "${PI_USER}@${PI_HOST}" "$@"
}
