# DhartiSense v1 — Schematic & Wiring

Wiring matches `firmware/main/app_config.c`. Optional blocks are marked **(OPT)**.

## Block diagram

```
                    ┌─────────────────────────────────────┐
  USB 5V ──────────►│         ESP32 DevKit                │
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
                              (OPT) A/B ──┴── RS485 NPK sensor
```

## Visual schematic

- [schematic.svg](./schematic.svg) — editable vector (print at any size)
- [schematic.png](./schematic.png) — quick reference image

## Bill of materials (v1)

| Ref | Qty | Part | Notes |
|-----|-----|------|-------|
| U1 | 1 | ESP32 DevKit (30/38-pin, USB-UART) | ESP-WROOM-32 class board |
| U2 | 1 | DHT22 (AM2302) | 3-wire, 3.3 V logic |
| R1 | 1 | 10 kΩ resistor | Pull-up on DHT22 DATA |
| U3 | 1 | Capacitive soil moisture sensor | Analog output (AOUT) |
| U4 | 1 | Capacitive soil moisture sensor **(OPT)** | Second probe |
| U5 | 1 | MAX485 (or SP3485) module **(OPT)** | 3.3 V RS485 transceiver |
| J1 | 1 | RS485 7-in-1 soil sensor **(OPT)** | Modbus RTU, A/B bus |
| — | — | Dupont wires / screw terminal | Keep sensor leads short |

## Pin assignment

| ESP32 signal | GPIO | Connected to |
|--------------|------|--------------|
| 3V3 | — | DHT22 VCC, soil sensors VCC, MAX485 VCC |
| GND | — | All sensor GND, MAX485 GND |
| DHT DATA | **4** | DHT22 DATA (via R1 10 kΩ to 3V3) |
| ADC1_CH6 | **34** | Soil sensor 1 AOUT (input only) |
| ADC1_CH7 | **35** | Soil sensor 2 AOUT **(OPT)** |
| UART1 TX | **17** | MAX485 DI **(OPT)** |
| UART1 RX | **16** | MAX485 RO **(OPT)** |
| RS485 DE/RE | **18** | MAX485 DE + RE (tied together) **(OPT)** |

> GPIO34 and GPIO35 are **input-only** on ESP32 — correct for analog soil probes.

## Detailed connections

### DHT22 (required)

| DHT22 pin | Connect to |
|-----------|------------|
| VCC | 3V3 |
| GND | GND |
| DATA | GPIO4 |
| — | 10 kΩ from DATA to 3V3 |

### Soil moisture sensor 1 (required)

| Sensor pin | Connect to |
|------------|------------|
| VCC | 3V3 |
| GND | GND |
| AOUT | GPIO34 |

### Soil moisture sensor 2 (optional)

| Sensor pin | Connect to |
|------------|------------|
| VCC | 3V3 |
| GND | GND |
| AOUT | GPIO35 |

Use corrosion-resistant capacitive probes (not raw DC-resistance nails). Many cheap modules output higher voltage when drier.

### RS485 NPK sensor (optional — firmware stub)

| MAX485 pin | Connect to |
|------------|------------|
| VCC | 3V3 |
| GND | GND |
| DI | GPIO17 (ESP TX) |
| RO | GPIO16 (ESP RX) |
| DE | GPIO18 |
| RE | GPIO18 (jumper DE↔RE) |
| A | Sensor A / D+ |
| B | Sensor B / D− |

| RS485 sensor | Bus |
|--------------|-----|
| VCC | External 5–24 V per sensor datasheet (often separate supply) |
| GND | Common GND with ESP32 **only if sensor allows it** |
| A, B | MAX485 A, B |

Check your NPK sensor manual for supply voltage, default Modbus address, and baud (default firmware: **9600**).

## Power notes

- DevKit is powered from **USB** (5 V → onboard 3.3 V regulator).
- DHT22 and capacitive soil boards run at **3.3 V**.
- RS485 soil probes often need **5–24 V** — use a separate supply if required; tie grounds together at one point.
- Field deployment: consider a 5 V USB power bank or 18650 + 5 V boost, then same DevKit USB input.

## Layout tips

1. Keep DHT22 leads **< 20 cm**; use shielded or twisted pair if longer.
2. Route soil sensor analog wires away from USB/UART switching noise.
3. Add **100 nF** ceramic cap near each sensor VCC pin if reads are noisy (optional).
4. RS485: use twisted pair for A/B; **120 Ω** termination at the far end of the bus if cable > 1 m and multiple devices.

## Firmware enable flags

| Feature | `app_config.c` |
|---------|----------------|
| Second soil probe | `s_soil_ch2_enabled = true/false` |
| RS485 NPK | `s_rs485_enabled = true` (after driver implemented) |

## Revision

| Rev | Date | Notes |
|-----|------|-------|
| 1.0 | 2026-07-05 | Initial v1 schematic for DevKit + DHT22 + 2× soil + RS485 stub |
