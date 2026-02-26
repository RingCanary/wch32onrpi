# Worklog

## 2026-02-22 (UTC)
- Located and reviewed cnlohr CH32 repo: `https://github.com/cnlohr/ch32fun`.
- Backed up existing board firmware on Pi:
  - `~/ch32fun/backups/ch32v003_flash_20260222_113625.bin`
- Validated onboard LED pin mapping:
  - LED1 on `PC4`
  - LED2 on `PD0`
- Built/flashed multiple LED firmware variants and confirmed behavior iteratively.
- Brought up UART diagnostics using CH-Link serial path:
  - TX `PD5`, RX `PD6`, `115200` baud.
- Added interactive LED/UART pattern control example (`led_uart_patterns`).
- Developed WS2812 pattern variants, then stabilized on `ws2812_6led_safe` due end-of-strip hardware failure.
- Set conservative brightness cap (`MAX_BRIGHTNESS=32`) and validated Pi5 telemetry (`throttled=0x0`, EXT5V around ~5.02V during tests).
- Final stable WS2812 data pin: `PC6`.
- Device is currently unplugged; scripts in this handoff handle missing device conditions with explicit errors.
