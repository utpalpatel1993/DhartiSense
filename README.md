# DhartiSense — Farmer's Friend field platform

**Farmer's Friend** is a solar-capable agritech product that helps farmers monitor soil, get weather-aware advice, and use AI for irrigation, nutrients, crop health, and Q&A — from a mobile app.

**DhartiSense** is the field-sensing layer of that product: hardware + firmware that reads soil and air sensors and publishes a stable JSON contract to a gateway or cloud. The mobile app talks to the **API**, not directly to the node.

| Layer | Role |
|-------|------|
| **L1 Field node** | ESP32 (production) or Raspberry Pi (prototype) — sensors |
| **L2 Gateway** | Optional Pi — MQTT, local API, offline buffer |
| **L3 Cloud** | Accounts, weather, AI advice, Q&A, photo diagnosis |
| **L4 Mobile** | Farmer's Friend app (Android + iOS) |

**Start here (full kit guide):** [docs/GETTING_STARTED.md](docs/GETTING_STARTED.md)  
**Product vision:** [docs/PRODUCT_VISION.md](docs/PRODUCT_VISION.md) · **Bring-up summary:** [docs/BRINGUP_PLAN.md](docs/BRINGUP_PLAN.md)  
**3D-print parts:** [mechanical/README.md](mechanical/README.md) · STLs in [`mechanical/stl/`](mechanical/stl/)

---

## Current status

| Area | Status |
|------|--------|
| ESP32 firmware (serial sensor loop) | Implemented — DHT22 + analog soil; RS485 stub |
| Pi sensor prototype | Scaffolded — `pi/` |
| Gateway / cloud / mobile | Scaffolded — see `gateway/`, `backend/`, `mobile/` |
| Solar + LTE field node | Planned (Phase 6+) |

**Recommended next step:** Phase 1–2 on a **Raspberry Pi B+** (you already have one) using the same JSON contract as ESP32, then a minimal API + mobile dashboard. See [PRODUCT_VISION.md §11](docs/PRODUCT_VISION.md#11-delivery-phases).

---

## Repository layout

```
dhartisense/
  README.md
  docs/
    PRODUCT_VISION.md     # Product architecture, AI placement, API, phases
    DATA_CONTRACT.md      # Canonical JSON schemas
    SCHEMATIC.md          # ESP32 wiring
    PROTOTYPE_BOM_CA.md   # Canada shopping (ESP32 + Pi paths)
  firmware/               # L1 ESP32 — ESP-IDF v5.x
  pi/                     # L1 Pi prototype daemon (Python)
  gateway/                # L2 MQTT + local API
  backend/                # L3 cloud services
  mobile/                 # L4 Farmer's Friend app
  scripts/                # ESP-IDF build / flash / monitor / release
```

---

## Two prototype paths

### A — Raspberry Pi first (recommended if you already have a Pi)

Validate sensors, JSON, and app flow **before** buying solar/ESP32 field hardware.

| Sensor | On Pi |
|--------|-------|
| DHT22 | GPIO + 10 kΩ pull-up |
| Capacitive soil | Needs **ADS1115** I2C ADC (Pi has no analog pins) |
| RS485 NPK/pH/EC | USB–RS485 dongle (simplest) or UART + MAX485 |

See [pi/README.md](pi/README.md) and [PROTOTYPE_BOM_CA.md](docs/PROTOTYPE_BOM_CA.md#path-b--raspberry-pi-prototype-recommended-first).

### B — ESP32 DevKit (production field-node path)

Bench bring-up of the eventual solar node. Built with **ESP-IDF v5.x** (`idf.py` + CMake), not Arduino IDE.

| Component | Connection |
|-----------|------------|
| **MCU** | ESP32 DevKit (30/38-pin, USB-UART) |
| **DHT22** | VCC → 3V3, GND → GND, DATA → **GPIO4** (10 kΩ to 3V3) |
| **Soil 1** | AOUT → **GPIO34**, VCC → 3V3, GND → GND |
| **Soil 2** (opt.) | AOUT → **GPIO35** |
| **RS485 NPK** (opt.) | TX **GPIO17**, RX **GPIO16**, DE/RE **GPIO18** via MAX485 |

Wiring: [docs/SCHEMATIC.md](docs/SCHEMATIC.md) · [SVG](docs/schematic.svg) · [PNG](docs/schematic.png)  
Canada BOM: [docs/PROTOTYPE_BOM_CA.md](docs/PROTOTYPE_BOM_CA.md)

---

## ESP32 firmware — build & flash

1. Install [ESP-IDF v5.x](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html).
2. Source the environment:

```bash
. $HOME/esp/esp-idf/export.sh
```

```bash
chmod +x scripts/*.sh *.sh
./check_env.sh                 # verify ESP-IDF + USB ports
./scripts/set_target.sh esp32  # first build only
./build.sh
./flash_monitor.sh             # or: ./flash_monitor.sh /dev/cu.usbserial-XXXX
```

From the repo root you can also call `./scripts/...` directly — see [scripts/README.md](scripts/README.md).

Default sample interval: **5 s** (`firmware/main/app_config.c`).

### Serial log line

```
I (12345) dhartisense: T=24.3C H=58.2% SOIL1=1842 SOIL2=2105 N=NA P=NA K=NA pH=NA EC=NA
```

| Field | Meaning |
|-------|---------|
| `T` / `H` | Ambient air from DHT22 |
| `SOIL1` / `SOIL2` | Raw ADC (typical capacitive: higher ≈ drier) |
| `N` `P` `K` `pH` `EC` | RS485 probe — `NA` until Modbus is implemented |

Release artifacts: `./scripts/release.sh` → `dist/`.

### Firmware components

- **`dht_sensor`** — DHT22 bit-bang on GPIO  
- **`soil_moisture`** — ADC1 oneshot (1–2 probes)  
- **`rs485_npk`** — Modbus RTU stub for NPK/pH/EC  
- **Planned:** `app_sync_mqtt` / HTTPS publish of [DATA_CONTRACT](docs/DATA_CONTRACT.md) readings  

---

## Architecture (no redesign)

```
Sensors → L1 node (Pi or ESP32) → MQTT/HTTPS → L2 gateway (opt.) / L3 cloud → L4 app
```

- **One JSON reading schema** for Pi and ESP32 — see [DATA_CONTRACT.md](docs/DATA_CONTRACT.md).  
- **Heavy AI (Q&A, crop photos, rich advice) runs in the cloud**, not on ESP32.  
- ESP32 may later add **edge rules** (e.g. critical dry) and optional tiny TFLite models.  
- App uses **HTTPS to API only** — not BLE-to-node as the primary product path.

---

## Documentation index

| Doc | Contents |
|-----|----------|
| [PRODUCT_VISION.md](docs/PRODUCT_VISION.md) | Farmer's Friend vision, layers, AI placement, API, phases |
| [DATA_CONTRACT.md](docs/DATA_CONTRACT.md) | Canonical JSON for readings, farm, insights, vision, chat |
| [SCHEMATIC.md](docs/SCHEMATIC.md) | ESP32 wiring + Pi notes |
| [PROTOTYPE_BOM_CA.md](docs/PROTOTYPE_BOM_CA.md) | Canada parts for ESP32 and Pi paths |
| [pi/README.md](pi/README.md) | Pi prototype |
| [gateway/README.md](gateway/README.md) | Local MQTT + API |
| [backend/README.md](backend/README.md) | Cloud services |
| [mobile/README.md](mobile/README.md) | Farmer's Friend app |

---

## License

TBD — add your preferred license before distribution.
