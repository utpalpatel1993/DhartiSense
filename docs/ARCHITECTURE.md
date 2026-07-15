# Farmer's Friend — Architecture Overview

Companion to [PRODUCT_VISION.md](./PRODUCT_VISION.md). Short reference for how layers connect.

---

## Layers

```
Mobile app (L4)
      │ HTTPS
Cloud / API (L3)  ←── weather, LLM, vision, accounts, time-series
      │ MQTT / HTTPS
Gateway Pi (L2)   ←── optional: Mosquitto, SQLite, offline buffer
      │ MQTT / HTTPS
Field node (L1)   ←── ESP32 solar (production) or Pi sensors (prototype)
```

**Rule:** the mobile app never talks to ESP32 or Pi GPIO. It only uses the API.

---

## Prototype vs production

| Concern | Prototype (now) | Production (later) |
|---------|-----------------|--------------------|
| Sensors | Raspberry Pi B+ | ESP32 DhartiSense Node |
| Power | USB / wall | Solar + battery |
| Publish | Python → MQTT/HTTP | ESP-IDF → MQTT/HTTP |
| API | `gateway/` on Pi | `backend/` cloud |
| App | `mobile/` → Pi or cloud URL | same app, production URL |

Same [DATA_CONTRACT.md](./DATA_CONTRACT.md) in both paths.

---

## AI placement

| Workload | Where |
|----------|--------|
| Threshold alerts, spike filter | Field node (optional) |
| Trends, offline cache | Gateway Pi (optional) |
| Irrigation/fertilizer advice, Q&A, photo diagnosis | Cloud |

ESP32 is for sensing and light rules — not LLMs or vision.

---

## Connectivity options

1. **Node → cloud** (farm Wi‑Fi or LTE modem)
2. **Node → Pi → cloud** (offline buffer)
3. **Phone → cloud** (app, photos, chat — always)

Farmers often have phone data before farm Wi‑Fi; design app + cloud as primary.

---

## Repo map

| Path | Layer |
|------|--------|
| `firmware/` | L1 ESP32 |
| `pi/` | L1 Pi sensor prototype |
| `gateway/` | L2 |
| `backend/` | L3 |
| `mobile/` | L4 |
| `docs/` | Vision, contracts, BOM, schematics |

---

## Related

- [PRODUCT_VISION.md](./PRODUCT_VISION.md)
- [DATA_CONTRACT.md](./DATA_CONTRACT.md)
- [SCHEMATIC.md](./SCHEMATIC.md)
- [PROTOTYPE_BOM_CA.md](./PROTOTYPE_BOM_CA.md)
