# firmware/ — DhartiSense ESP32 field node

ESP-IDF project for the **Farmer's Friend** production field node (L1).

| Status | Detail |
|--------|--------|
| Sensors | DHT22 + capacitive soil ADC implemented; RS485 NPK stub |
| Output | Serial log (bench); MQTT/HTTPS publish planned |
| Contract | Readings map to [`docs/DATA_CONTRACT.md`](../docs/DATA_CONTRACT.md) |

## Build

From repo root (ESP-IDF sourced):

```bash
./scripts/build.sh
./scripts/flash.sh /dev/cu.usbserial-XXXX
./scripts/monitor.sh /dev/cu.usbserial-XXXX
```

## Prototype note

Phase 1–2 sensor bring-up can use **Raspberry Pi B+** instead — see [`../pi/README.md`](../pi/README.md). Keep the same JSON contract so this firmware can replace the Pi later without app changes.

## Layout

```
firmware/
  main/           # app_main, config, sensors, logging
  components/
    dht_sensor/
    soil_moisture/
    rs485_npk/    # Modbus stub
```
