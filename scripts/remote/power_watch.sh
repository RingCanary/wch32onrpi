#!/usr/bin/env bash
set -euo pipefail

INTERVAL="${1:-2}"
if [[ ! "$INTERVAL" =~ ^[0-9]+$ ]]; then
  echo "Interval must be integer seconds." >&2
  exit 1
fi

while true; do
  ts="$(date -u +'%Y-%m-%d %H:%M:%S UTC')"
  throttled="$(vcgencmd get_throttled 2>/dev/null || echo 'throttled=unknown')"
  pmic="$(vcgencmd pmic_read_adc 2>/dev/null || true)"

  ext5v="$(printf '%s\n' "$pmic" | awk '$1=="EXT5V_V" {print $2; exit}')"
  vdd_core_a="$(printf '%s\n' "$pmic" | awk '$1=="VDD_CORE_A" {print $2; exit}')"
  sys3v3_a="$(printf '%s\n' "$pmic" | awk '$1=="3V3_SYS_A" {print $2; exit}')"

  [[ -n "$ext5v" ]] || ext5v="EXT5V_V=na"
  [[ -n "$vdd_core_a" ]] || vdd_core_a="VDD_CORE_A=na"
  [[ -n "$sys3v3_a" ]] || sys3v3_a="3V3_SYS_A=na"

  printf '%s  %s  %s  %s  %s\n' "$ts" "$throttled" "$ext5v" "$vdd_core_a" "$sys3v3_a"
  sleep "$INTERVAL"
done
