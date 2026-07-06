# DhartiSense

ESP32-based **farmer field node** that reads ambient weather and soil data on-site, logs readings over serial, and is structured for future sync to a phone or gateway.

Built with **ESP-IDF v5.x** (not Arduino IDE). The firmware uses `idf.py` and CMake with clear component boundaries.

## Hardware (v1)

| Component | Connection |
|-----------|------------|
| **MCU** | ESP32 DevKit (30/38-pin, USB-UART) |
| **DHT22** | VCC → 3V3, GND → GND, DATA → **GPIO4** (10 kΩ pull-up to 3V3) |
| **Soil sensor 1** | AOUT → **GPIO34** (ADC1_CH6), VCC → 3V3, GND → GND |
| **Soil sensor 2** (optional) | AOUT → **GPIO35** (ADC1_CH7), VCC → 3V3, GND → GND |
| **RS485 NPK** (optional, stub) | UART1 TX → **GPIO17**, RX → **GPIO16**, DE/RE → **GPIO18** via MAX485, A/B to sensor |

Default sample interval: **5 seconds** (configurable in `firmware/main/app_config.c`).

**Wiring schematic:** see [docs/SCHEMATIC.md](docs/SCHEMATIC.md) · [SVG](docs/schematic.svg) · [PNG](docs/schematic.png)

**Canada prototype BOM:** see [docs/PROTOTYPE_BOM_CA.md](docs/PROTOTYPE_BOM_CA.md) — parts, tools, suppliers, and cost estimates.

## Repository layout

```
dhartisense/
  README.md
  firmware/           # ESP-IDF project
    main/             # app entry, config, sensor orchestration, logging
    components/       # dht_sensor, soil_moisture, rs485_npk (stub)
  scripts/            # build, flash, monitor, release
  dist/               # release binaries (created by release.sh)
```

## Prerequisites — ESP-IDF

1. Install [ESP-IDF v5.x](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html) (v5.1+ recommended).
2. Source the environment in each shell session:

```bash
. $HOME/esp/esp-idf/export.sh
```

Or adjust the path in the helper scripts if your install lives elsewhere.

## Build

From the repo root:

```bash
chmod +x scripts/*.sh
./scripts/build.sh
```

This runs `idf.py build` inside `firmware/`.

## Flash

Connect the DevKit via USB and find the serial port (e.g. `/dev/ttyUSB0` on Linux, `/dev/cu.usbserial-*` on macOS):

```bash
./scripts/flash.sh /dev/cu.usbserial-0001
# or
PORT=/dev/cu.usbserial-0001 ./scripts/flash.sh
```

## Serial monitor

```bash
./scripts/monitor.sh /dev/cu.usbserial-0001
```

Exit the monitor with `Ctrl+]`.

You can also combine flash + monitor:

```bash
cd firmware && idf.py -p /dev/cu.usbserial-0001 flash monitor
```

## Reading the log line

Every sample period the firmware prints one compact line, for example:

```
I (12345) dhartisense: T=24.3C H=58.2% SOIL1=1842 SOIL2=2105 N=NA P=NA K=NA pH=NA EC=NA
```

| Field | Meaning |
|-------|---------|
| `T` | Ambient temperature (°C) from DHT22 |
| `H` | Relative humidity (%) from DHT22 |
| `SOIL1` / `SOIL2` | Raw ADC counts (higher ≈ drier for typical capacitive probes) |
| `N`, `P`, `K`, `pH`, `EC` | RS485 NPK sensor — `NA` until Modbus driver is implemented |

Tune soil moisture scaling in `app_config.c` (`soil_dry_raw` / `soil_wet_raw`) and use `soil_moisture_raw_to_percent()` when you need percentages.

## Release build

```bash
./scripts/release.sh
```

Copies versioned `.bin` / `.elf` artifacts into `dist/`.

## Components

- **`dht_sensor`** — bit-banged DHT22 protocol on a GPIO.
- **`soil_moisture`** — ADC1 oneshot reads for 1–2 analog probes.
- **`rs485_npk`** — stub interface for future Modbus RTU NPK/pH/EC sensor.

## License

TBD — add your preferred license before distribution.
