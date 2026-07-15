# Gateway (L2) — planned

Optional **Raspberry Pi** services between field nodes and cloud:

| Service | Role |
|---------|------|
| Mosquitto | MQTT broker for node publishes |
| Local API | Same `/v1` routes as cloud for LAN prototype |
| SQLite | Offline history buffer |
| Forwarder | Sync to cloud when internet returns |

## Why optional

Farms without a Pi can publish **node → cloud** directly. The gateway adds offline resilience and a local API for early mobile testing.

## Related

- [ARCHITECTURE.md](../docs/ARCHITECTURE.md)
- [pi/](../pi/) — sensor daemon that can publish into this gateway
- [DATA_CONTRACT.md](../docs/DATA_CONTRACT.md)
