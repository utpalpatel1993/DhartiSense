# DhartiSense — 3D-printable mechanical parts

Prototype fixtures and field mounts for the ESP32 kit. Sources are OpenSCAD (parametric). Ready-to-print STLs are in [`stl/`](./stl/).

**Print first:** cradle, tray, DHT cage, soil keeper, cable clips.  
**Print next:** enclosure + stake + NPK collar.

## Parts

| STL | Purpose | Approx size |
|-----|---------|-------------|
| `01_esp32_cradle.stl` | Hold DevKit on desk; USB-C cutout | ~57 × 33 × 10 mm |
| `02_module_tray.stl` | Breadboard + MAX485 wells | ~150 × 65 × 10 mm |
| `03_dht22_cage.stl` | Vented shield for AM2302 / DHT22 | ~24 × 36 × 16 mm |
| `04_soil_probe_keeper.stl` | Clamp capacitive PCB + soil stake | ~34 × 30 × 120 mm |
| `05_cable_clip.stl` | Strain relief for sensor leads | ~18 × 12 × 8 mm |
| `06_enclosure_base.stl` | Field node box (USB + 4 cable holes) | ~114 × 82 × 30 mm |
| `07_enclosure_lid.stl` | Lid for base (M3 corners) | ~114 × 82 × 8 mm |
| `08_npk_probe_collar.stl` | Depth collar for 45×15 mm RS485 body | ~55 × 25 × 18 mm |
| `09_ground_stake_plate.stl` | Stake + plate for enclosure | ~124 × 92 × 215 mm |

## Assumed part dimensions (sources)

| Part | Assumed size | Notes |
|------|--------------|-------|
| ESP32 DevKit (30-pin) | 52.5 × 28.5 mm | DOIT/ELEGOO-class; clones vary ±2 mm |
| Half breadboard | 83 × 55 mm | Common kit size |
| MAX485 module | 44 × 14.5 mm | Blue TTL boards |
| Capacitive soil v1.2 | 98 × 23 mm | Electronics ~top 28 mm |
| DHT22 body | ~16 × 28 × 8 mm | Modules vary — sand cage if tight |
| RS485 7-in-1 body | 45 × 15 × ~130 mm | Niubol-class epoxy body |

Tune clearances in [`scad/dhartisense_dims.scad`](./scad/dhartisense_dims.scad) (`CLEAR`, board sizes), then re-export.

## Library print settings

| Setting | Suggestion |
|---------|------------|
| Material | **PLA** indoor / bench; **PETG** outdoor if available |
| Layer height | 0.2 mm |
| Infill | 20–30% (stake / keeper: 40%+) |
| Walls | 3 perimeters |
| Supports | Usually **none**; stake tip may need light supports depending on orientation |
| Orientation | Flat faces on bed; stake plate print stake vertical if height allows, else horizontal with supports |

### Orientation tips

- **Cradle / tray / lid / base / cage / clip / collar:** flat on bed as exported  
- **Soil keeper / ground stake:** print with plate on bed and stake pointing up **if** printer Z ≥ part height; otherwise print stake horizontal  

## Fit & weather notes

1. Measure your ESP32 and DHT module with a caliper if the cradle/cage is tight — bump `CLEAR` to `0.8` or board dims by +1 mm.  
2. FDM is **not waterproof**. For outdoor use: PETG + silicone on lid lip + cable glands / hot-glue exits.  
3. Keep capacitive soil **electronics above soil**; only the blade tip is buried.  
4. DHT cage needs airflow — do not seal the vents.  
5. Enclosure M3 holes align with the stake plate; use M3×12–16 screws + nuts.

## Regenerate STLs

```bash
cd mechanical
python3 generate_stls.py
# or: ./export_stls.sh
```

Parametric OpenSCAD sources are in [`scad/`](./scad/) for editing in the OpenSCAD GUI (`brew install --cask openscad`). The committed STLs come from `generate_stls.py` (same dimensions).

## Hardware not printed

M3 screws/nuts, optional rubber gasket, PG7/PG9 glands, zip ties, 5–12 V probe supply mount (use tray or enclosure cavity).
