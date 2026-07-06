# DhartiSense — Canada Prototype BOM & Tools

Prototype shopping guide for building a DhartiSense field node in Canada. Targets the lowest practical cost with links to common suppliers.

**Firmware wiring:** matches `firmware/main/app_config.c` and [SCHEMATIC.md](./SCHEMATIC.md).

---

## Build overview

| Layer | What it does |
|-------|----------------|
| ESP32 DevKit | Main MCU, USB flash/monitor |
| DHT22 | Ambient air temperature + humidity |
| Capacitive soil probe | Simple analog soil moisture (GPIO34) |
| RS485 7-in-1 probe | Soil moisture, temp, **EC, pH, NPK** via Modbus |
| MAX485 module | UART ↔ RS485 bridge for the NPK probe |

---

## Tier 1 — Core electronics

| Qty | Part | Spec | Est. CAD | Where to order |
|-----|------|------|----------|----------------|
| 1 | ESP32 DevKit | 30-pin, CP2102 or CH340, USB cable included | $11–15 | [ELEGOO 2-pack ~$22](https://www.amazon.ca/dp/B0D8T7Z1P5) (~$11/board) |
| 1 | DHT22 module | AM2302, 3-pin (not DHT11) | $8–12 | Amazon.ca — search “DHT22 AM2302 module” |
| 1 | Capacitive soil sensor | v1.2 analog, 3-pin VCC/GND/AOUT | $5–8 | [5-pack ~$20–25](https://www.amazon.ca/dp/B0BTHL6M19) (~$4–5 each) |
| 1 | RS485 7-in-1 soil probe | Modbus RTU: moisture, temp, EC, pH, NPK | $105–135 | [Amazon ~$132](https://www.amazon.ca/dp/B0F8R93R83) |
| 1 | MAX485 TTL module | RS485 transceiver with DE/RE pins | $3–14 | [5-pack ~$14](https://www.amazon.ca/dp/B08DG2RBTW) |
| 1 | 10 kΩ resistor | DHT22 DATA pull-up to 3V3 | $0 | Included in resistor kit |
| 1 | Resistor kit | Assorted 1/4 W | $8–10 | Amazon.ca |
| 1 | Breadboard + jumpers | 400-tie + M/M, M/F dupont | $10–14 | Amazon.ca “breadboard jumper kit” |

---

## Tier 2 — Power (required for NPK probe)

| Qty | Part | Spec | Est. CAD | Notes |
|-----|------|------|----------|-------|
| 1 | 5 V DC adapter | 1 A+ wall plug | $8–12 | Probe needs **5–12 V** (not 3.3 V) |
| — | Common ground | Wire | $0 | Tie ESP32 GND ↔ MAX485 GND ↔ probe GND |

ESP32 stays on **USB 5 V**. NPK probe uses **separate 5–12 V supply**. Share ground at one point.

---

## Tier 3 — Optional

| Qty | Part | Est. CAD | Why |
|-----|------|----------|-----|
| 1 | Second soil probe | $5 | GPIO35 / dual-zone (from 5-pack) |
| 1 | Project box | $8–12 | Field prototype enclosure |
| 1 | Twisted pair for A/B | $5 | RS485 bus, ~2 m |
| 1 | 120 Ω resistor | $0 | Bus termination if cable > 1 m |

---

## Wiring summary

### DHT22 (required)

| DHT22 | ESP32 |
|-------|-------|
| VCC | 3V3 |
| GND | GND |
| DATA | GPIO4 + 10 kΩ pull-up to 3V3 |

### Capacitive soil (required for analog path)

| Sensor | ESP32 |
|--------|-------|
| VCC | 3V3 |
| GND | GND |
| AOUT | GPIO34 (sensor 1), GPIO35 (sensor 2, optional) |

### RS485 pH/NPK (MAX485 + 7-in-1 probe)

| MAX485 | ESP32 DevKit |
|--------|--------------|
| VCC | 3V3 (see logic-level note below) |
| GND | GND |
| DI | GPIO17 (TX) |
| RO | GPIO16 (RX) |
| DE + RE | GPIO18 (tie DE and RE together) |
| A, B | Probe RS485 A, B |

| NPK probe | Connection |
|-----------|------------|
| VCC | 5–12 V external supply (+) |
| GND | Common ground |
| A, B | MAX485 A, B |

**Logic-level note:** Many MAX485 boards are 5 V logic; ESP32 GPIO is 3.3 V. Prefer a **3.3 V / SP3485** module, or use a voltage divider on RO → GPIO16.

---

## Tools

### You already have

- Digital multimeter

### Required (breadboard build, no soldering)

| Tool | Est. CAD |
|------|----------|
| Laptop + USB | $0 |
| Breadboard + dupont wires | in BOM |

**Multimeter checks before power-on:**

1. ESP32 3V3 rail
2. Probe supply 5–12 V (per label)
3. Continuity: ESP GND ↔ MAX485 GND ↔ probe GND
4. No short between 3.3 V and GND

### Nice to have

| Tool | Est. CAD |
|------|----------|
| Small screwdriver set | $8–12 |
| Helping hands / clips | $10–15 |
| Label tape | $5 |

### Only for soldered builds

| Tool | Est. CAD |
|------|----------|
| Soldering iron | $25–80 |
| Solder + flux | $10–15 |
| Wire strippers | $10–15 |

---

## Cost summary (CAD, before tax)

| Path | Est. total | Ship time |
|------|------------|-----------|
| **Amazon.ca (fast, full stack)** | ~$175–210 | 2–5 days |
| **Hybrid** (Amazon MCU + AliExpress probe) | ~$120–160 | 2–5 d + 3–6 wk |
| **AliExpress (lowest cost)** | ~$95–130 | 3–6 weeks |

Add provincial tax (e.g. ~13% HST in Ontario).

**Largest cost:** RS485 7-in-1 probe (~$100–135 on Amazon.ca).

---

## Where to order (Canada)

| Store | Best for | URL |
|-------|----------|-----|
| Amazon.ca | Fast one-stop | https://www.amazon.ca |
| AliExpress | Lowest unit cost | https://www.aliexpress.com |
| RobotShop | Boards + sensors | https://www.robotshop.com/ca |
| PiShop | Dev boards | https://www.pishop.ca |
| Canada Robotix | ESP32 / modules | https://www.canadarobotix.com |
| Power Mark Solution | RS485 soil probes | https://www.powermarksolution.com |

### Search terms

- `ELEGOO ESP32 development board`
- `DHT22 AM2302 temperature humidity module`
- `capacitive soil moisture sensor v1.2 analog`
- `MAX485 TTL RS485 module 3.3V`
- `RS485 Modbus soil sensor 7 in 1 NPK pH EC`
- `breadboard jumper wire kit`
- `resistor kit 1/4W assorted`

---

## Amazon.ca one-cart list (~$190 pre-tax)

1. ELEGOO ESP32 2-pack
2. DHT22 AM2302 module
3. Capacitive soil sensor (1 from 5-pack)
4. MAX485 module (1 from 5-pack)
5. Breadboard + jumper kit
6. Resistor kit
7. [RS485 7-in-1 NPK/pH probe](https://www.amazon.ca/dp/B0F8R93R83)
8. 5 V 1 A DC adapter

---

## Sensor overlap note

The RS485 probe reports **soil moisture + soil temperature**. Keep **DHT22** for ambient air. The cheap capacitive probe is useful as a backup while `rs485_npk` Modbus firmware is still stubbed.

---

## Firmware status

- DHT22 + analog soil: **implemented**
- RS485 NPK/pH/EC: **stub** — set `s_rs485_enabled = true` in `app_config.c` after Modbus driver is added
- Default UART: **9600 baud**, address **0x01** (confirm in sensor manual)

**NPK accuracy:** budget probes use rapid/inductive NPK — good for trends, not lab precision. pH, EC, and moisture are more reliable day-to-day.

---

## Related docs

- [SCHEMATIC.md](./SCHEMATIC.md) — full wiring tables
- [schematic.svg](./schematic.svg) — printable diagram
- [README](../README.md) — build and flash instructions

---

*Last updated: 2026-07-06*
