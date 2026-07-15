# DhartiSense — Bench Bring-up Plan (what you have now)

Start with the parts that already arrived. Do **not** wait for DHT22 / RS485 NPK to flash and prove the ESP32 + soil path.

**Follow the full walkthrough:** [GETTING_STARTED.md](./GETTING_STARTED.md)

**Product context:** [PRODUCT_VISION.md](./PRODUCT_VISION.md) · Wiring: [SCHEMATIC.md](./SCHEMATIC.md)

---

## 1. Inventory — received vs still needed

### You have

| Item | Source | Role |
|------|--------|------|
| ELEGOO ESP32 DevKit (2×, USB-C, WROOM-32) | [Amazon](https://a.co/d/0a2hvLm5) | MCU — correct chip for this firmware |
| Electronics / breadboard kit (breadboard, jumpers, resistors, LEDs, …) | [Amazon](https://a.co/d/0bCx8f3K) | Prototyping; **10 kΩ** for DHT later |
| Capacitive soil moisture sensor(s) | [Amazon](https://a.co/d/05G6auun) | Analog soil → GPIO34 |
| Soldering iron kit | — | Headers, permanent joints later |
| Digital multimeter | (already) | Continuity / voltage checks |

### Still needed for full v1 node (order when ready)

| Item | Why | Priority |
|------|-----|----------|
| **DHT22 (AM2302)** | Air temp + humidity | High — next sensor order |
| **USB-C data cable** | Flash board (charge-only cables fail) | High — if not in box |
| **RS485 7-in-1 NPK/pH** + MAX485 + 5–12 V supply | Nutrients / pH / EC | Medium — after soil works |
| Laptop with ESP-IDF | Build / flash | Required |

### Optional later

- Second soil probe → GPIO35  
- Project box, solar stack (Phase 6)

---

## 2. Soldering plan (use iron wisely)

Do **not** solder sensors to the ESP32 pins yet.

| Step | What to solder | When |
|------|----------------|------|
| **S1** | Male pin headers on ESP32 **if** they are not already soldered | First session — so board can sit in breadboard |
| **S2** | Leave soil sensor with its factory header / cable | Plug with Dupont wires |
| **S3** | Permanent soldered harness / stripboard | Only after serial readings look good for days |

**Iron basics:** tip clean, tin tip, heat pad+pin ~2–3 s, apply solder, cool without tugging. Use flux if joints look dull. Ventilate.

If headers are already soldered on the ELEGOO board: skip S1; go straight to breadboard wiring.

---

## 3. Phased bring-up (this weekend → next)

### Phase 0 — Desk setup (30–60 min)

1. Unpack ESP32, identify **USB-C**, **EN** (reset), **BOOT** (IO0) buttons.  
2. Install / source [ESP-IDF v5.x](https://docs.espressif.com/projects/esp-idf/en/latest/esp32/get-started/index.html).  
3. Confirm a **data** USB-C cable (power LED + Mac/PC shows a serial device).  
4. Multimeter: with board USB-powered, measure **3V3 → GND** ≈ 3.3 V.

### Phase 1 — Blink / flash smoke test (no sensors)

Goal: prove the board flashes with DhartiSense (or a stock `hello_world`).

```bash
cd dhartisense
chmod +x scripts/*.sh *.sh
./check_env.sh
./scripts/set_target.sh esp32    # first time
./build.sh
./scripts/list_ports.sh
./flash_monitor.sh               # or pass /dev/cu.usbserial-XXXX
```

Scripts live in `scripts/` (wrappers also at repo root). See [scripts/README.md](../scripts/README.md).

**Success:** serial banner + sensor task running (DHT may warn/fail — OK without DHT wired).

If flash fails: hold **BOOT**, click **EN**, release BOOT after upload starts; try another USB port/cable.

### Phase 2 — Soil sensor only (today’s hardware)

Temporarily treat soil channel 2 as off so unused GPIO35 does not confuse you.

**Firmware tweak (recommended before first soil test):** in `firmware/main/app_config.c` set:

```c
static bool s_soil_ch2_enabled = false;
```

**Wiring (breadboard):**

```
Soil sensor          ESP32 DevKit
───────────          ────────────
VCC          →       3V3
GND          →       GND
AOUT         →       GPIO34
```

Use male–female Dupont from sensor cable to breadboard / ESP32 rails. Keep soil probe **dry in air** for first test, then press into damp soil / wet tip later for calibration.

**Success log example:**

```
SOIL1=<number> SOIL2=-1
```

- Dry air: typically **higher** raw (often ~2500–3500)  
- Wet: typically **lower** raw (often ~1000–1800)  
Tune `soil_dry_raw` / `soil_wet_raw` in `app_config.c` after you record both.

**Multimeter check:** AOUT vs GND should sit roughly **0–3 V** (sensor dependent).

### Phase 3 — Add DHT22 (when it arrives)

```
DHT22          ESP32
─────          ─────
VCC     →      3V3
GND     →      GND
DATA    →      GPIO4
          also 10 kΩ from DATA → 3V3  (from breadboard kit)
```

**Success:**

```
T=xx.xC H=yy.y% SOIL1=...
```

### Phase 4 — Calibrate + document

1. Record dry/wet soil raw values.  
2. Update `soil_dry_raw` / `soil_wet_raw`.  
3. Optional: second soil probe on GPIO35, set `s_soil_ch2_enabled = true`.  
4. Photo your breadboard wiring for the repo / yourself.

### Phase 5 — NPK stack (when ordered)

MAX485 + RS485 probe + 5–12 V supply; enable Modbus driver later. Do **not** block Phase 2–3 on this.

---

## 4. Breadboard layout (recommended)

```
     [ USB-C ── ESP32 DevKit straddling breadboard center ]
              3V3 rail ── soil VCC
              GND rail ── soil GND
              GPIO34 ──── soil AOUT

  Leave room on the side for DHT22 + 10k when it arrives.
```

Tips:

- Power the ESP32 from **USB only** for now (do not also feed 5 V into VIN from another supply unless you know the board).  
- Soil sensor **VCC = 3V3** for this firmware path (matches schematic). If AOUT stays stuck at 0, some cheap modules need ~5 V on VCC — try carefully and re-measure AOUT &lt; 3.3 V before GPIO34.  
- Do not leave wet soil on the electronics board — only the probe tip goes in soil/water.

---

## 5. Session checklist

| # | Task | Done |
|---|------|------|
| 1 | Headers soldered (if needed) | ☐ |
| 2 | ESP-IDF installed + `idf.py --version` works | ☐ |
| 3 | USB data cable confirmed | ☐ |
| 4 | Flash + monitor banner | ☐ |
| 5 | Soil wired (3V3 / GND / GPIO34) | ☐ |
| 6 | Dry vs wet SOIL1 changes | ☐ |
| 7 | `s_soil_ch2_enabled = false` until 2nd probe | ☐ |
| 8 | Order DHT22 if not in kit | ☐ |
| 9 | (Later) DHT22 + 10k | ☐ |
| 10 | (Later) NPK / MAX485 | ☐ |

---

## 6. Safety

- Soldering iron: stand, tip away from wires/skin, unplug when done.  
- Never short **3V3** to **5V** or **GND**.  
- Capacitive soil tip can go in soil/water; **keep the PCB electronics dry**.  
- Work on a non-conductive desk; ESD: touch metal chassis occasionally.

---

## 7. What “done for this week” looks like

You can call Week 1 a success when:

1. ESP32 flashes DhartiSense firmware.  
2. Serial shows changing **SOIL1** dry vs wet.  
3. You have dry/wet calibration notes.  
4. DHT22 is ordered or in hand for the next session.

Pi path and cloud app stay on the roadmap — this week is **ESP32 + soil bench proof**.

---

## Related

- [SCHEMATIC.md](./SCHEMATIC.md)
- [PROTOTYPE_BOM_CA.md](./PROTOTYPE_BOM_CA.md)
- [README](../README.md) — build / flash scripts
