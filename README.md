# wch32onrpi

CH32V003 + WCH-Link handoff/workbench for Raspberry Pi workflows.

## What’s inside
- `codes/ch32fun_examples/`
  - `ws2812_6led_safe` (current stable WS2812 firmware)
  - `led_uart_patterns` (UART-controlled LED patterns)
  - `uart_pd5_pd6_diag` (UART diagnostic firmware)
- `codes/backups/` baseline flash image backup
- `scripts/` local wrappers + Pi-side helper scripts
- `refs/` links and hardware notes
- `worklogs/` session notes

## Hardware mapping used
- LED1: `PC4` (active-low)
- LED2: `PD0` (active-low)
- UART: `PD5` TX, `PD6` RX @ `115200`
- WS2812 DIN: `PC6`

## Local setup
1. `cp .env.example .env`
2. Fill `.env` with:
   - `PI_HOST`
   - `PI_USER`
   - `PI_KEY`
   - optional `REMOTE_DIR`

## Quick use
- Sync to Pi: `./scripts/pi-sync-handoff.sh`
- Build sanity: `./scripts/pi-build-sanity.sh`
- Flash WS2812 firmware: `./scripts/pi-flash-ws2812.sh`
- UART screen: `./scripts/pi-serial-screen.sh`
- Power telemetry: `./scripts/pi-power-watch.sh`

## Restore backup
- Local wrapper: `./scripts/pi-restore-backup.sh`
- On Pi: `./scripts/remote/restore_backup.sh <backup.bin>`
