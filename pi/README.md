# Pi prototype (L1 bring-up)

Raspberry Pi sensor daemon for **Farmer's Friend** Phase 1–2.

Use an existing **Pi B+** (or newer) to validate DHT22, optional ADS1115 soil ADC, and RS485 NPK **before** deploying solar ESP32 nodes.

## Goals

- Emit the same JSON as [DATA_CONTRACT.md](../docs/DATA_CONTRACT.md)
- Log readings locally; later POST/MQTT to `gateway/`
- No redesign when porting reads to `firmware/`

## Planned layout

```
pi/
  README.md                 ← this file
  requirements.txt          ← planned
  dhartisense_daemon.py     ← planned
  sensors/
    dht22.py
    soil_adc.py             ← ADS1115
    rs485_npk.py
  config.example.yaml
```

## Hardware (Pi path)

| Sensor | Interface |
|--------|-----------|
| DHT22 | GPIO + 10 kΩ pull-up |
| Capacitive soil | ADS1115 I2C ADC |
| RS485 7-in-1 | USB–RS485 or UART + MAX485 |

See [PROTOTYPE_BOM_CA.md](../docs/PROTOTYPE_BOM_CA.md) Path A and [SCHEMATIC.md](../docs/SCHEMATIC.md).

## Status

**Scaffold only.** Implementation is the next coding milestone after hardware arrives.

## Related

- [PRODUCT_VISION.md](../docs/PRODUCT_VISION.md)
- [ARCHITECTURE.md](../docs/ARCHITECTURE.md)
- [gateway/](../gateway/) — MQTT + local API
