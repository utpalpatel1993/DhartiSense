# DhartiSense — Bench Bring-up Plan

Short companion to the full walkthrough. **Do the steps in:** [GETTING_STARTED.md](./GETTING_STARTED.md)

**Product context:** [PRODUCT_VISION.md](./PRODUCT_VISION.md) · Wiring: [SCHEMATIC.md](./SCHEMATIC.md)

---

## 1. Inventory — full kit received

### You have

| Item | Role |
|------|------|
| ELEGOO ESP32 DevKit (2×, USB-C, WROOM-32) | MCU — headers already fitted (no soldering) |
| Miuzei breadboard / electronics kit | Breadboard, jumpers, **10 kΩ** for DHT |
| Capacitive soil moisture sensor(s) | Analog soil → GPIO34 |
| DHT22 (AM2302) | Air temp + humidity → GPIO4 |
| MAX485 TTL ↔ RS485 module | UART bridge for Modbus probe |
| RS485 7-in-1 soil probe | Soil moisture, temp, pH, EC, NPK |
| Soldering iron kit | Optional — not needed for breadboard |
| Digital multimeter | Continuity / voltage |

### Still verify / buy if missing

| Item | Why |
|------|-----|
| **USB-C data cable** | Flash (charge-only cables fail) |
| **5–12 V DC adapter** (1 A+) | Power RS485 probe (not from ESP32 3.3 V) |

### Optional later

- Second capacitive probe → GPIO35  
- Enclosure, solar stack (Phase 6)  
- Raspberry Pi as gateway (not required for this bench path)

---

## 2. Soldering

**Not required** for this bring-up — ESP32 headers are already on the board. Use Dupont / kit jumpers on the breadboard.

Permanent harness / stripboard only after serial readings look good for days.

---

## 3. Phased bring-up (summary)

| Phase | Action | Success |
|-------|--------|---------|
| **0** | ESP-IDF + `./build.sh` | Build OK |
| **1** | Flash ESP32 alone | Banner in monitor |
| **2** | Capacitive soil → GPIO34 | `SOIL1` dry ≠ wet |
| **3** | DHT22 → GPIO4 + 10 kΩ | Real `T=` / `H=` |
| **4** | MAX485 + probe + 5–12 V | Wired; NPK still `NA` (stub) |
| **5** | Implement Modbus in `rs485_npk.c` | `N= P= K= pH= EC=` live |

Full wiring diagrams and commands: [GETTING_STARTED.md](./GETTING_STARTED.md).

```bash
. "$HOME/esp/esp-idf/export.sh"
cd ~/Karma-Projects/dhartisense
./check_env.sh
./scripts/set_target.sh esp32    # first time
./build.sh
./scripts/list_ports.sh
./flash_monitor.sh
```

---

## 4. Pin quick reference

| Pin | Function |
|-----|----------|
| GPIO4 | DHT22 DATA (+ 10 kΩ to 3V3) |
| GPIO34 | Capacitive soil AOUT |
| GPIO17 / 16 / 18 | MAX485 DI / RO / DE+RE |
| 3V3 + GND | Logic power + common ground |
| Probe VCC | Separate **5–12 V**; GND tied to ESP32 GND |

---

## 5. Firmware status (honest)

| Feature | Status |
|---------|--------|
| DHT22 | Implemented |
| Capacitive soil | Implemented (calibrate dry/wet in `app_config.c`) |
| RS485 / Modbus NPK | **Stub** — returns `NA` until driver written |
| Wi‑Fi / cloud publish | Later |
| Mobile / backend | Scaffold only |

After Phase 4 wiring is done, ask to implement Modbus (include probe model / label photo if possible).

---

## 6. Safety

- Unplug USB before rewiring.  
- Never short 3V3 ↔ 5V ↔ GND.  
- Keep sensor PCBs dry; only probe tips in soil/water.  
- Common-ground the probe supply; check adapter polarity.

---

*Aligned with full kit — 2026-07-17. Details in GETTING_STARTED.md.*
