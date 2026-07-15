# DhartiSense scripts

POSIX shell helpers for the ESP32 firmware under `firmware/`.

## Quick start (bench bring-up)

```bash
cd /path/to/dhartisense
chmod +x scripts/*.sh

./scripts/check_env.sh          # ESP-IDF + USB port check
./scripts/set_target.sh esp32   # first time only
./scripts/build.sh
./scripts/list_ports.sh
./scripts/flash_monitor.sh      # or: ./scripts/flash_monitor.sh /dev/cu.usbserial-XXXX
```

Exit serial monitor with **Ctrl+]**.

## Scripts

| Script | Purpose |
|--------|---------|
| `check_env.sh` | Verify ESP-IDF install and list serial ports |
| `set_target.sh` | `idf.py set-target esp32` (classic WROOM-32) |
| `build.sh` | Compile firmware |
| `flash.sh` | Flash to board (`PORT=` or arg) |
| `monitor.sh` | Serial log viewer |
| `flash_monitor.sh` | Flash then monitor (most used day-to-day) |
| `list_ports.sh` | Show `/dev/cu.*` / `/dev/ttyUSB*` devices |
| `clean.sh` | `idf.py fullclean` |
| `release.sh` | Build + copy bins to `dist/` |

Shared helpers live in `lib/common.sh` (sourced by the scripts above).

## Port selection

```bash
./scripts/flash.sh /dev/cu.usbserial-0001
PORT=/dev/cu.usbserial-0001 ./scripts/monitor.sh
./scripts/flash_monitor.sh    # auto-picks if exactly one port is present
```

## Requirements

- ESP-IDF **v5.x** installed (default path `$HOME/esp/esp-idf`)
- Classic **ESP32-WROOM-32** DevKit
- USB-C **data** cable (not charge-only)

See [docs/BRINGUP_PLAN.md](../docs/BRINGUP_PLAN.md).
