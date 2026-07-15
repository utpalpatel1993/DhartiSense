# DhartiSense — Data Contract

Canonical JSON shapes shared by **Pi prototype**, **ESP32 firmware**, **gateway**, **cloud**, and **Farmer's Friend** mobile app.

Firmware maps from `app_sensor_readings_t` (`firmware/main/app_sensors.h`). Product context: [PRODUCT_VISION.md](./PRODUCT_VISION.md).

---

## 1. Sensor reading (node → cloud / gateway)

MQTT topic: `dhartisense/{farm_id}/{device_id}/readings`  
HTTP: `POST /v1/devices/{device_id}/readings`

```json
{
  "schema_version": 1,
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
    "moisture_pct_2": null,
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

### Field mapping from firmware

| JSON | `app_sensor_readings_t` |
|------|-------------------------|
| `air.temp_c` | `temperature_c` |
| `air.rh_pct` | `humidity_pct` |
| `air.ok` | `dht_ok` |
| `soil.moisture_raw_1` | `soil_raw1` |
| `soil.moisture_raw_2` | `soil_raw2` |
| `npk.n_mg_kg` | `nitrogen` |
| `npk.p_mg_kg` | `phosphorus` |
| `npk.k_mg_kg` | `potassium` |
| `soil.ph` | `ph` |
| `soil.ec_ms_cm` | `ec` |
| `npk.available` | `npk_available` |

Use `null` for unavailable optional fields. Do not omit keys when a sensor path is enabled but failed — set `ok` / `available` false.

---

## 2. Farm profile (app → cloud)

```json
{
  "schema_version": 1,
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

---

## 3. Insight / advice (cloud → app)

```json
{
  "schema_version": 1,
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

`type` values (v0): `irrigation`, `fertilizer`, `weather`, `sensor_fault`, `general`.

---

## 4. Vision request (app → cloud)

```json
{
  "schema_version": 1,
  "farm_id": "farm-uuid",
  "field_id": "field-uuid",
  "crop": "wheat",
  "image_url": "https://...",
  "context": "yellow spots on lower leaves",
  "type": "crop_disease"
}
```

`type`: `crop_disease` | `soil_photo`.

Response (sketch): ranked diagnoses, confidence, suggested actions, disclaimer.

---

## 5. Q&A (app → cloud)

```json
{
  "schema_version": 1,
  "farm_id": "farm-uuid",
  "message": "Should I add nitrogen this week?",
  "context": {
    "latest_reading": {},
    "crop": "wheat",
    "recent_insights": []
  }
}
```

---

## 6. Compatibility rules

1. Bump `schema_version` only on breaking changes.
2. Clients ignore unknown fields (forward compatible).
3. Timestamps are Unix seconds UTC (`ts`).
4. Units are SI / agronomy-common as named (`_c`, `_pct`, `_mg_kg`, `_ms_cm`).

---

## Revision

| Rev | Date | Notes |
|-----|------|-------|
| 1.0 | 2026-07-08 | Extracted from PRODUCT_VISION; firmware field map |
