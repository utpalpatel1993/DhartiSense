# Backend — DhartiSense API (L3)

Cloud / server services for **Farmer's Friend**.

## Responsibilities

| Service | Purpose |
|---------|---------|
| Auth | Farmer accounts, JWT |
| Farms / fields | Profile, location, crop |
| Readings ingest | `POST /devices/{id}/readings` |
| History | Time-series query for charts |
| Weather | Forecast for farm lat/lon |
| Insights | Rule engine → later ML |
| Chat | LLM Q&A with farm context |
| Vision | Crop disease / soil photo analysis |

## Prototype vs production

| Stage | Host |
|-------|------|
| Early | Same FastAPI app as `gateway/` on Pi |
| Production | Cloud VM / managed platform |

## Planned layout

```
backend/
  app/
    main.py
    routers/
    services/
  requirements.txt
  Dockerfile
```

## Related

- [DATA_CONTRACT.md](../docs/DATA_CONTRACT.md)
- [PRODUCT_VISION.md](../docs/PRODUCT_VISION.md) §8 API sketch
