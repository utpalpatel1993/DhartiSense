# DhartiSense — Schematic & Wiring

Wiring for the **ESP32 field node** (production L1). Matches `firmware/main/app_config.c`.

For the **Raspberry Pi B+ prototype** path, see [PROTOTYPE_BOM_CA.md](./PROTOTYPE_BOM_CA.md) § Pi path and [pi/README.md](../pi/README.md).

Optional blocks are marked **(OPT)**.

**Product context:** [PRODUCT_VISION.md](./PRODUCT_VISION.md) · [ARCHITECTURE.md](./ARCHITECTURE.md)

---

## Block diagram (ESP32 node)

```
                    ┌─────────────────────────────────────┐
  USB / solar ─────►│         ESP32 DevKit                │
                    │  3V3 ────────┬───────────┬──────────┼──► DHT22 VCC
                    │  GND ────────┴───────────┴──────────┼──► common GND
                    │                                     │
                    │  GPIO4  ──────► DHT22 DATA ◄── 10k ─┤──► 3V3
                    │  GPIO34 ──────► Soil-1 AOUT         │
                    │  GPIO35 ──────► Soil-2 AOUT (OPT)   │
                    │  GPIO17 (TX) ─► MAX485 DI   (OPT)    │
                    │  GPIO16 (RX) ◄─ MAX485 RO   (OPT)    │
                    │  GPIO18 ──────► MAX485 DE+RE (OPT)   │
                    └─────────────────────────────────────┘
                                          │
                              (OPT) A/B ──┴── RS485 NPK / pH / EC sensor
```

## Visual schematic

- [schematic.svg](./schematic.svg) — editable vector
- [schematic.png](./schematic.png) — quick reference

## Bill of materials (ESP32 node v1)

| Ref | Qty | Part | Notes |
|-----|-----|------|-------|
| U1 | 1 | ESP32 DevKit (30/38-pin, USB-UART) | ESP-WROOM-32 class |
| U2 | 1 | DHT22 (AM2302) | Ambient air temp + RH |
| R1 | 1 | 10 kΩ resistor | Pull-up on DHT22 DATA |
| U3 | 1 | Capacitive soil moisture sensor | Analog AOUT |
| U4 | 1 | Capacitive soil moisture **(OPT)** | Second probe |
| U5 | 1 | MAX485 / SP3485 module **(OPT)** | Prefer 3.3 V logic |
| J1 | 1 | RS485 7-in-1 soil sensor **(OPT)** | Modbus RTU: moisture, temp, pH, EC, NPK |
| — | — | Dupont / screw terminal | Keep sensor leads short |

**Production (later):** solar panel, charge controller, battery, weatherproof enclosure, optional LTE modem.

## Pin assignment (ESP32)

| ESP32 signal | GPIO | Connected to |
|--------------|------|--------------|
| 3V3 | — | DHT22 VCC, soil VCC, MAX485 VCC |
| GND | — | All sensor GND, MAX485 GND |
| DHT DATA | **4** | DHT22 DATA (+ R1 10 kΩ to 3V3) |
| ADC1_CH6 | **34** | Soil sensor 1 AOUT (input-only) |
| ADC1_CH7 | **35** | Soil sensor 2 AOUT **(OPT)** |
| UART1 TX | **17** | MAX485 DI **(OPT)** |
| UART1 RX | **16** | MAX485 RO **(OPT)** |
| RS485 DE/RE | **18** | MAX485 DE + RE tied **(OPT)** |

## Detailed connections

### DHT22 (required)

| DHT22 | Connect to |
|-------|------------|
| VCC | 3V3 |
| GND | GND |
| DATA | GPIO4 |
| — | 10 kΩ DATA → 3V3 |

### Capacitive soil 1 (required for analog path)

| Sensor | Connect to |
|--------|------------|
| VCC | 3V3 |
| GND | GND |
| AOUT | GPIO34 |

### Capacitive soil 2 (optional)

| Sensor | Connect to |
|--------|------------|
| VCC | 3V3 |
| GND | GND |
| AOUT | GPIO35 |

Use **capacitive** probes (not resistive nails). Many modules read higher ADC when drier.

### RS485 NPK / pH / EC (optional — firmware stub)

| MAX485 | Connect to |
|--------|------------|
| VCC | 3V3 (or 5 V per module — see logic note) |
| GND | GND |
| DI | GPIO17 (ESP TX) |
| RO | GPIO16 (ESP RX) |
| DE + RE | GPIO18 (jumpered) |
| A / B | Probe A / B |

| RS485 probe | Bus |
|-------------|-----|
| VCC | External **5–24 V** per datasheet |
| GND | Common GND with ESP32 |
| A, B | MAX485 A, B |

Default firmware UART: **9600 baud**, Modbus address **0x01** (confirm in sensor manual).

**Logic-level note:** Prefer **3.3 V / SP3485** modules. If MAX485 is 5 V-only, use a divider on RO → GPIO16.

## Power notes

- Bench: DevKit from **USB 5 V**.
- DHT22 + capacitive soil: **3.3 V**.
- RS485 probe: often **5–12 V** separate supply; common ground.
- Field (Phase 6+): solar → charge controller → battery → ESP32; deep sleep between samples.

## Layout tips

1. DHT22 leads **&lt; 20 cm** when possible.
2. Keep analog soil wires away from USB/UART noise.
3. Optional **100 nF** near each sensor VCC if noisy.
4. RS485: twisted pair A/B; **120 Ω** termination if cable &gt; 1 m.

## Firmware enable flags

| Feature | `app_config.c` |
|---------|----------------|
| Second soil probe | `s_soil_ch2_enabled` |
| RS485 NPK | `s_rs485_enabled` (after Modbus driver) |

## Pi prototype wiring (summary)

| Sensor | Pi B+ |
|--------|-------|
| DHT22 DATA | GPIO4 + 10 kΩ to 3.3 V |
| Capacitive soil AOUT | **ADS1115** A0 (I2C) — Pi has no ADC |
| RS485 probe | USB–RS485 → `/dev/ttyUSB0` (simplest) |

Full Pi BOM: [PROTOTYPE_BOM_CA.md](./PROTOTYPE_BOM_CA.md).

## Revision

| Rev | Date | Notes |
|-----|------|-------|
| 1.0 | 2026-07-05 | Initial ESP32 v1 schematic |
| 1.1 | 2026-07-08 | Farmer's Friend context; Pi path; solar/LTE notes |
