# Farmer's Friend — Product Vision & Architecture

**DhartiSense** is the field-sensing layer of **Farmer's Friend**: a solar-capable agritech platform that helps farmers monitor soil, get weather-aware advice, and use AI for irrigation, nutrients, crop health, and Q&A — all from a mobile app.

This document is the north star for hardware, firmware, gateway, cloud, and mobile development. Build phases against it so Pi prototypes, ESP32 nodes, and the app share one data contract and do not require redesign later.

---

## 1. Product summary

### What farmers get

| Capability | Description |
|------------|-------------|
| **Soil monitoring** | Moisture, NPK, pH, EC, soil temperature — live and historical in the app |
| **Air / weather context** | Ambient temp/humidity at the node; forecasts and alerts for the farm location |
| **Farm profile** | Location, crop type, field boundaries, planting dates, notes |
| **Smart suggestions** | When to water, fertilize, or take action — based on sensors + weather + crop |
| **AI Q&A** | Chat in the app: “Why are my leaves yellow?” with farm and sensor context |
| **Vision help** | Photo of crop disease or soil → diagnosis steps and recommendations |
| **Connectivity** | Phone LTE/5G, farm Wi‑Fi, or field node on LTE; optional local gateway when offline |

### Product naming

| Layer | Working name |
|-------|----------------|
| Full product | **Farmer's Friend** |
| Field hardware | **DhartiSense Node** |
| Mobile app | **Farmer's Friend** (Android + iOS) |
| Cloud platform | **DhartiSense API** (backend services) |

---

## 2. System architecture (four layers)

```
┌──────────────────────────────────────────────────────────────────┐
│  L4 — MOBILE APP                                                 │
│  Dashboard · maps · alerts · AI chat · photo upload · farm setup │
│  Talks only to API (HTTPS), not directly to field hardware       │
└───────────────────────────────┬──────────────────────────────────┘
                                │ Wi‑Fi / LTE / 5G
┌───────────────────────────────▼──────────────────────────────────┐
│  L3 — CLOUD / SERVER                                             │
│  Accounts · farms · time-series DB · weather APIs                  │
│  LLM Q&A · vision (disease/soil photos) · recommendation engine  │
└───────────────────────────────┬──────────────────────────────────┘
                                │ MQTT / HTTPS
┌───────────────────────────────▼──────────────────────────────────┐
│  L2 — GATEWAY (optional) — e.g. Raspberry Pi at farm/home        │
│  MQTT broker · local API cache · offline buffer · light rules      │
└───────────────────────────────┬──────────────────────────────────┘
                                │ MQTT / HTTPS (LAN or internet)
┌───────────────────────────────▼──────────────────────────────────┐
│  L1 — FIELD NODE — DhartiSense (ESP32 + solar, production)       │
│  Sensors · sample · publish · deep sleep · edge rules (optional) │
└──────────────────────────────────────────────────────────────────┘
```

### Design rules (avoid redesign)

1. **Mobile app → API only** — never couples to ESP32 or Pi wiring.
2. **One reading JSON schema** — Pi prototype, ESP32 firmware, and cloud ingest the same shape.
3. **Heavy AI in cloud** — Q&A, photo analysis, and rich agronomy models run on server; nodes stay thin.
4. **Gateway is optional** — farms without Pi talk node → cloud; Pi adds offline resilience.
5. **Prototype on Pi first** — validate sensors and app before solar ESP32 deployment.

---

## 3. What runs where

| Feature | Field node (ESP32) | Pi gateway | Cloud | Mobile app |
|---------|-------------------|------------|-------|------------|
| Soil / air sensor reads | ✅ | — | store | display |
| Solar + low power | ✅ | ❌ | — | — |
| Farm profile & location | — | cache | ✅ | ✅ UI |
| Weather forecast | — | optional | ✅ APIs | ✅ |
| Irrigation / fertilizer advice | simple rules | trends | ✅ AI | ✅ |
| AI Q&A chat | ❌ | ❌ | ✅ LLM | ✅ UI |
| Crop disease photo | ❌ | ❌ | ✅ vision | camera |
| Soil photo analysis | ❌ | ❌ | ✅ vision | camera |
| Offline reading buffer | ✅ NVS/flash | ✅ DB | — | cached UI |
| Critical dry alert (no internet) | ✅ edge rule | — | — | when synced |

### AI placement

| Tier | Role | Examples |
|------|------|----------|
| **Edge (ESP32)** | Fast reflexes | Threshold alerts, spike filtering, optional tiny TFLite model (KB scale) |
| **Gateway (Pi)** | Local brain (optional) | 7-day trends, offline API, scikit-learn / small ONNX |
| **Cloud** | Deep intelligence | LLM Q&A, vision models, multi-season learning, weather fusion |

ESP32 is **not** sufficient for LLMs or photo diagnosis. Those belong in **cloud** (with optional Pi caching).

---

## 4. Field node (production target)

### Hardware (DhartiSense Node v1)

| Component | Purpose |
|-----------|---------|
| ESP32 DevKit class MCU | Wi‑Fi, BLE (debug), low power modes |
| DHT22 | Ambient air temperature + relative humidity |
| Capacitive soil probe(s) | Analog soil moisture (ADC) |
| RS485 7-in-1 probe (optional) | Soil moisture, temp, pH, EC, NPK (Modbus) |
| MAX485 or USB-RS485 | RS485 transceiver |
| Solar panel + charge controller + battery | Field power |
| Enclosure | Weather-resistant node housing |
| LTE modem (Phase 6+) | Rural farms without Wi‑Fi |

Wiring and pins: see [SCHEMATIC.md](./SCHEMATIC.md). Firmware pins: `firmware/main/app_config.c`.

### Node behaviour

1. Wake on interval (or interrupt).
2. Read sensors → `app_sensor_readings_t`.
3. Apply edge rules (optional).
4. Publish JSON to MQTT or POST to API.
5. Deep sleep to save solar budget.

---

## 5. Prototype path (Raspberry Pi B+)

Use an existing **Pi B+** to validate sensors and software **before** ESP32 + solar.

| Sensor on Pi | Interface |
|--------------|-----------|
| DHT22 | GPIO (e.g. GPIO4) + 10 kΩ pull-up |
| Capacitive soil | **ADS1115** I2C ADC (Pi has no analog pins) |
| RS485 NPK | USB–RS485 dongle or UART + MAX485 |

Pi runs a Python daemon that emits the **same JSON** as ESP32 firmware. The mobile app and cloud do not change when moving to ESP32 nodes.

**Pi B+ notes:** no built-in Wi‑Fi (use Ethernet or USB dongle); 512 MB RAM is enough for Mosquitto + light API + SQLite.

Repo paths: [`pi/`](../pi/README.md) (prototype daemon), [`gateway/`](../gateway/README.md) (MQTT + API).

---

## 6. Connectivity model

| Path | Use case |
|------|----------|
| **Phone LTE/5G → cloud** | App, Q&A, photo upload — works anywhere |
| **Farm Wi‑Fi → cloud** | Field node publishes directly |
| **Node LTE → cloud** | Remote fields without Wi‑Fi (later) |
| **Node → Pi gateway → cloud** | Offline buffer; sync when internet returns |

Farmers often have **mobile data** before farm Wi‑Fi — design **app + cloud** as primary; the field node is an automated data source.

---

## 7. Data contract

### 7.1 Sensor reading (node → cloud)

Canonical payload. Maps from firmware `app_sensor_readings_t` and Pi prototype.

```json
{
  "device_id": "node-01",
  "farm_id": "farm-uuid",
  "field_id": "field-uuid",
  "ts": 1720396800,
  "air": {
    "temp_c": 24.3,
    "rh_pct": 58.2,
    "ok": true
  },
  "soil": {
    "moisture_raw_1": 1842,
    "moisture_raw_2": 2105,
    "moisture_pct_1": 42.0,
    "temp_c": 18.5,
    "ph": 6.8,
    "ec_ms_cm": 1.2
  },
  "npk": {
    "n_mg_kg": 45,
    "p_mg_kg": 12,
    "k_mg_kg": 38,
    "available": true
  },
  "edge_alerts": ["soil_dry"]
}
```

MQTT topic suggestion: `dhartisense/{farm_id}/{device_id}/readings`

### 7.2 Farm profile (app → cloud)

```json
{
  "farm_id": "farm-uuid",
  "name": "North 40",
  "location": {
    "lat": 51.0447,
    "lon": -114.0719,
    "timezone": "America/Edmonton"
  },
  "fields": [
    {
      "field_id": "field-uuid",
      "name": "Plot A",
      "crop": "wheat",
      "planted_at": "2026-05-01",
      "area_ha": 2.5
    }
  ]
}
```

### 7.3 Advice / insight (cloud → app)

```json
{
  "farm_id": "farm-uuid",
  "ts": 1720396800,
  "insights": [
    {
      "type": "irrigation",
      "severity": "medium",
      "title": "Consider watering Plot A",
      "body": "Soil moisture trending low; no rain forecast for 48h.",
      "field_id": "field-uuid"
    }
  ],
  "weather_summary": {
    "forecast_rain_mm_48h": 0,
    "air_temp_max_c": 28
  }
}
```

### 7.4 Vision request (app → cloud)

```json
{
  "farm_id": "farm-uuid",
  "field_id": "field-uuid",
  "crop": "wheat",
  "image_url": "https://...",
  "context": "yellow spots on lower leaves",
  "type": "crop_disease"
}
```

Response includes ranked diagnoses, confidence, and suggested actions (not a substitute for agronomist advice — disclose in app).

### 7.5 Q&A (app → cloud)

```json
{
  "farm_id": "farm-uuid",
  "message": "Should I add nitrogen this week?",
  "context": {
    "latest_reading": { },
    "crop": "wheat",
    "recent_insights": [ ]
  }
}
```

LLM uses farm profile + latest readings + weather; answers are advisory.

---

## 8. API sketch (v0)

Base URL: `https://api.dhartisense.example/v1` (or Pi LAN: `http://raspberrypi.local:8080/v1` during prototype).

| Method | Endpoint | Purpose |
|--------|----------|---------|
| `POST` | `/auth/login` | Farmer account |
| `GET` | `/farms` | List farms |
| `POST` | `/farms` | Create farm + location |
| `GET` | `/farms/{id}/readings/latest` | Dashboard |
| `GET` | `/farms/{id}/readings?from=&to=` | History charts |
| `POST` | `/devices/{id}/readings` | Node ingest (API key) |
| `GET` | `/farms/{id}/insights` | AI suggestions |
| `POST` | `/farms/{id}/chat` | Q&A message |
| `POST` | `/farms/{id}/vision` | Upload photo + analysis |
| `GET` | `/farms/{id}/weather` | Forecast for farm location |

**Auth:** JWT for mobile; device API keys for nodes.

**Prototype:** implement `POST /devices/{id}/readings`, `GET .../readings/latest`, and `GET .../insights` (rules-only) on Pi first.

---

## 9. Mobile app (Farmer's Friend)

### Screens (MVP → full)

| Phase | Screens |
|-------|---------|
| MVP | Login, farm setup, live readings, simple alerts |
| v1 | History charts, weather card, field map pin |
| v2 | AI insights feed, irrigation/fertilizer cards |
| v3 | AI chat, photo upload (disease/soil) |

### Tech recommendation

- **Flutter** or **React Native** — one codebase for Android + iOS
- HTTP client → DhartiSense API
- Image picker → vision endpoint
- Push notifications for alerts (FCM / APNs)

App **never** speaks BLE/MQTT to ESP32 in production — only HTTPS to API.

---

## 10. Repository roadmap

```
dhartisense/
  README.md
  docs/
    PRODUCT_VISION.md      ← this document
    DATA_CONTRACT.md       ← JSON schemas (node / farm / insights / vision / Q&A)
    SCHEMATIC.md           ← ESP32 wiring
    PROTOTYPE_BOM_CA.md    ← Canada shopping (ESP32 + Pi paths)
  firmware/                ← L1 ESP32 (ESP-IDF) — serial bring-up done
  pi/                      ← L1 Pi B+ prototype — scaffold
  gateway/                 ← L2 Mosquitto + local API — scaffold
  backend/                 ← L3 cloud API + AI — scaffold
  mobile/                  ← L4 Farmer's Friend app — scaffold
  scripts/                 ← ESP-IDF build / flash / monitor / release
```

---

## 11. Delivery phases

| Phase | Goal | Hardware | Software |
|-------|------|----------|----------|
| **1** | Trust sensor data | **Pi B+** + DHT22 + RS485 NPK (+ ADS1115 if analog soil) | Pi daemon, log validation |
| **2** | App shows live soil | Same | Gateway API on Pi, mobile dashboard |
| **3** | Farm context | Same | Farm/field CRUD, geolocation, weather API |
| **4** | Smart suggestions | Same | Rule engine → insights endpoint |
| **5** | AI Q&A + photos | Same | Cloud LLM + vision; app chat & camera |
| **6** | Field node | ESP32 + solar + enclosure | Port sensors from Pi; MQTT publish |
| **7** | Scale | Many nodes, LTE option | Multi-tenant cloud, OTA, device fleet |

**Current status (2026-07-08):**

- ESP32 firmware: DHT22 + analog soil working over serial; RS485 stub
- Docs: product vision, data contract, schematic, Canada BOM (ESP32 + Pi)
- Scaffolds: `pi/`, `gateway/`, `backend/`, `mobile/` (README placeholders)
- **Recommended next:** implement Phase 1–2 on **Raspberry Pi B+** using [DATA_CONTRACT.md](./DATA_CONTRACT.md)

---

## 12. Non-goals (for early phases)

- Running LLMs on ESP32 or Pi B+
- Mobile app talking directly to ESP32 over BLE as primary architecture
- Lab-grade NPK accuracy claims (budget RS485 probes are trend/reference tools)
- Replacing agronomists — app provides **decision support**, not medical-grade diagnosis

---

## 13. Related documents

- [ARCHITECTURE.md](./ARCHITECTURE.md) — short layer diagram
- [DATA_CONTRACT.md](./DATA_CONTRACT.md) — canonical JSON schemas
- [SCHEMATIC.md](./SCHEMATIC.md) — ESP32 wiring
- [PROTOTYPE_BOM_CA.md](./PROTOTYPE_BOM_CA.md) — Canada shopping (ESP32 + Pi)
- [README](../README.md) — project overview and build instructions
- [`pi/README.md`](../pi/README.md) · [`gateway/README.md`](../gateway/README.md) · [`backend/README.md`](../backend/README.md) · [`mobile/README.md`](../mobile/README.md)

---

## 14. Revision history

| Rev | Date | Notes |
|-----|------|-------|
| 1.0 | 2026-07-07 | Initial Farmer's Friend product vision and architecture |
| 1.1 | 2026-07-08 | Pi-first Phase 1; repo scaffolds; DATA_CONTRACT link; status update |
