# Farmer's Friend — Mobile App (L4)

Cross-platform **Android + iOS** app. Talks **only to HTTPS API** (cloud or Pi gateway) — never directly to ESP32 or sensors.

## Screens (roadmap)

| Phase | Screens |
|-------|---------|
| MVP | Login, farm setup, live readings, simple alerts |
| v1 | History charts, weather card, field map pin |
| v2 | AI insights feed, irrigation / fertilizer cards |
| v3 | AI chat, photo upload (disease / soil) |

## Tech recommendation

- **Flutter** or **React Native**
- HTTP client → DhartiSense API
- Image picker → vision endpoint
- Push notifications (FCM / APNs)

## Design rules

1. Base URL configurable (Pi LAN for prototype, cloud for production).
2. Same JSON as [DATA_CONTRACT.md](../docs/DATA_CONTRACT.md).
3. No BLE/MQTT to field nodes in production UI.

## Status

**Planned.** Scaffold after Phase 2 API exists on Pi.

## Related

- [PRODUCT_VISION.md](../docs/PRODUCT_VISION.md) §9
- [ARCHITECTURE.md](../docs/ARCHITECTURE.md)
