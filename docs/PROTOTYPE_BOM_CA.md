# Farmer's Friend — Canada Prototype BOM & Tools

Shopping guide for building a **Farmer's Friend** prototype in Canada. Two paths:

| Path | When to use | Est. CAD (pre-tax) |
|------|-------------|---------------------|
| **A — Raspberry Pi B+** (recommended first) | You already have a Pi; validate sensors + API + app | **~$40–160** (sensors only if Pi owned) |
| **B — ESP32 field node** | Bench-test production MCU before solar enclosure | **~$95–210** |

**Product vision:** [PRODUCT_VISION.md](./PRODUCT_VISION.md)  
**Wiring:** [SCHEMATIC.md](./SCHEMATIC.md) · ESP32 pins in `firmware/main/app_config.c`  
**Parts in hand — start here:** [GETTING_STARTED.md](./GETTING_STARTED.md) · [BRINGUP_PLAN.md](./BRINGUP_PLAN.md)

---

## Path A — Raspberry Pi B+ (recommended Phase 1)

Use your existing Pi as the sensor host. Same JSON contract as ESP32 later.

### Extra parts (Pi-specific)

| Qty | Part | Spec | Est. CAD | Notes |
|-----|------|------|----------|-------|
| 1 | DHT22 module | AM2302 | $8–12 | Air temp/RH — GPIO + 10 kΩ |
| 1 | RS485 7-in-1 soil probe | Modbus NPK/pH/EC | $105–135 | [Amazon ~$132](https://www.amazon.ca/dp/B0F8R93R83) |
| 1 | USB–RS485 adapter **or** MAX485 | USB dongle preferred on Pi | $10–20 | Simpler than GPIO UART |
| 1 | 5–12 V DC adapter | 1 A+ for probe | $8–12 | Probe power (not from Pi 3.3 V) |
| 1 | ADS1115 I2C ADC **(OPT)** | 16-bit | $5–10 | Only if using capacitive soil on Pi |
| 1 | Capacitive soil sensor **(OPT)** | Analog v1.2 | $5–8 | Needs ADS1115 on Pi |
| 1 | Dupont / jumper wires | — | $5–10 | Or use electronics kit |
| — | Ethernet or USB Wi‑Fi dongle | Pi B+ has no Wi‑Fi | $0–20 | Ethernet is simplest |

### Pi Path A cost

| Scenario | Est. CAD |
|----------|----------|
| Pi owned + DHT22 + USB-RS485 + NPK probe + 5 V supply | **~$130–180** |
| Skip NPK first (DHT22 only) | **~$15–25** |
| Add capacitive soil + ADS1115 | **+$10–18** |

### Pi wiring (quick)

```
DHT22:  VCC→3.3V, GND→GND, DATA→GPIO4 + 10k to 3.3V
NPK:    USB–RS485 → /dev/ttyUSB0; probe A/B → adapter; probe VCC→5–12V; common GND
Soil:   AOUT→ADS1115 A0; ADS1115→I2C (SDA/SCL, 3.3V, GND)
```

---

## Path B — ESP32 field node (Phase 6 prep / parallel bench)

### Tier 1 — Core electronics

| Qty | Part | Spec | Est. CAD | Where |
|-----|------|------|----------|-------|
| 1 | ESP32 DevKit | 30-pin, CP2102/CH340, USB-C preferred | $11–15 | [ELEGOO 2-pack](https://www.amazon.ca/dp/B0D8T7Z1P5) |
| 1 | DHT22 module | AM2302 | $8–12 | Amazon.ca |
| 1 | Capacitive soil sensor | Analog v1.2 | $5–8 | [5-pack](https://www.amazon.ca/dp/B0BTHL6M19) |
| 1 | RS485 7-in-1 soil probe | Modbus NPK/pH/EC | $105–135 | [Amazon](https://www.amazon.ca/dp/B0F8R93R83) |
| 1 | MAX485 TTL module | Prefer 3.3 V / SP3485 | $3–14 | [5-pack](https://www.amazon.ca/dp/B08DG2RBTW) |
| 1 | Electronics kit | Breadboard, resistors (10 kΩ), jumpers | $20–25 | [Miuzei kit](https://www.amazon.ca/dp/B0BTHLML16) |

### Tier 2 — Power for NPK

| Qty | Part | Est. CAD | Notes |
|-----|------|----------|-------|
| 1 | 5 V DC adapter 1 A+ | $8–12 | Probe supply; common GND with ESP32 |

### Tier 3 — Optional / later

| Qty | Part | Est. CAD | Why |
|-----|------|----------|-----|
| 1 | Second soil probe | $5 | GPIO35 |
| 1 | Project box | $8–12 | Bench enclosure |
| 1 | Solar panel + charge controller + battery | $40–100+ | Field power (Phase 6) |
| 1 | LTE modem module | $30–80 | Rural node without Wi‑Fi (Phase 7) |

### Path B cost summary

| Path | Est. CAD | Ship |
|------|----------|------|
| Amazon.ca full stack | ~$175–210 | 2–5 days |
| Hybrid (AliExpress probe) | ~$120–160 | mixed |
| AliExpress lowest | ~$95–130 | 3–6 weeks |

---

## Shared shopping list (Amazon.ca)

Useful for either path:

1. DHT22 AM2302 module — [example pack](https://www.amazon.ca/gp/product/B0DCWB8Y48)
2. Capacitive soil 5-pack — [B0BTHL6M19](https://www.amazon.ca/gp/product/B0BTHL6M19)
3. MAX485 5-pack — [B08DG2RBTW](https://www.amazon.ca/gp/product/B08DG2RBTW)
4. Electronics kit — [B0BTHLML16](https://www.amazon.ca/gp/product/B0BTHLML16)
5. ESP32 2-pack (Path B) — [B0D8T7Z1P5](https://www.amazon.ca/gp/product/B0D8T7Z1P5)
6. RS485 7-in-1 NPK/pH — [B0F8R93R83](https://www.amazon.ca/dp/B0F8R93R83)
7. 5 V 1 A DC adapter

**No duplicates between those five shortlisted links** (kit, MAX485, soil, DHT22, ESP32). Functional overlap: capacitive soil vs RS485 soil moisture — keep DHT22 for **air**; RS485 for **soil** nutrients.

---

## Tools

### You already have

- Digital multimeter

### Required

| Tool | Notes |
|------|-------|
| Laptop | Flash ESP32 or SSH to Pi |
| Breadboard / jumpers | Or electronics kit |
| Multimeter | 3.3 V, probe 5–12 V, common GND continuity |

### Nice to have

| Tool | Est. CAD |
|------|----------|
| Screwdriver set | $8–12 |
| Helping hands | $10–15 |
| Label tape | $5 |

---

## Where to order (Canada)

| Store | Best for | URL |
|-------|----------|-----|
| Amazon.ca | Fast one-stop | https://www.amazon.ca |
| AliExpress | Lowest unit cost | https://www.aliexpress.com |
| RobotShop | Boards + sensors | https://www.robotshop.com/ca |
| PiShop | Pi accessories, ADS1115 | https://www.pishop.ca |
| Canada Robotix | ESP32 / modules | https://www.canadarobotix.com |
| Power Mark Solution | RS485 soil probes | https://www.powermarksolution.com |

### Search terms

- `DHT22 AM2302 temperature humidity module`
- `capacitive soil moisture sensor v1.2 analog`
- `MAX485 TTL RS485 module 3.3V` / `USB RS485 adapter`
- `RS485 Modbus soil sensor 7 in 1 NPK pH EC`
- `ADS1115 ADC module`
- `ELEGOO ESP32 development board`

---

## Sensor roles (avoid confusion)

| Sensor | Measures | Replaces DHT22? |
|--------|----------|-----------------|
| DHT22 | **Air** temp + RH | — |
| Capacitive soil | **Soil** moisture (analog) | No |
| RS485 7-in-1 | **Soil** moisture, temp, pH, EC, NPK | No — keep DHT22 for air |

NPK on budget probes is trend/reference quality, not lab-grade.

---

## Firmware / software status

| Component | Status |
|-----------|--------|
| ESP32 DHT22 + analog soil | Implemented (`firmware/`) |
| ESP32 RS485 Modbus | Stub — enable after driver |
| Pi daemon | Scaffold — `pi/` |
| Gateway / cloud / mobile | Scaffold — `gateway/`, `backend/`, `mobile/` |

---

## Related docs

- [PRODUCT_VISION.md](./PRODUCT_VISION.md)
- [ARCHITECTURE.md](./ARCHITECTURE.md)
- [DATA_CONTRACT.md](./DATA_CONTRACT.md)
- [SCHEMATIC.md](./SCHEMATIC.md)
- [README](../README.md)

---

*Last updated: 2026-07-08*
