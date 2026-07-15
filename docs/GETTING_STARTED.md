# Getting Started — Current BOM (what you have today)

Hands-on guide for your **arrived parts only**. Goal for this session: flash DhartiSense and see **soil moisture (`SOIL1`)** change dry → wet.

| You have | You do **not** need yet |
|----------|-------------------------|
| ELEGOO ESP32 (USB-C, WROOM-32) ×2 | DHT22 |
| Miuzei breadboard kit | RS485 NPK / MAX485 |
| Capacitive soil sensor(s) | Solar / enclosure |
| Soldering iron kit | Pi gateway / mobile app |
| Digital multimeter | |

**Repo:** https://github.com/utpalpatel1993/DhartiSense  
**Local path:** `~/Karma-Projects/dhartisense` (or your clone)

---

## Checklist overview

| Step | Task | Time |
|------|------|------|
| 1 | Unpack & identify parts | 10 min |
| 2 | Solder ESP32 headers (if needed) | 20–40 min |
| 3 | Install ESP-IDF on Mac | 30–60 min |
| 4 | Build firmware | 5–15 min |
| 5 | Plug USB + find port | 5 min |
| 6 | Flash + monitor (no sensors) | 5 min |
| 7 | Wire soil sensor | 10 min |
| 8 | Flash again + calibrate | 15 min |

---

## Step 1 — Unpack and identify

### ESP32 board (ELEGOO)

Find:

- **USB-C** port  
- **EN** (reset) button  
- **BOOT** (IO0) button  
- Labels **3V3**, **GND**, **GPIO34** (often printed as `34`)

Use a **USB-C data cable**. Charge-only cables power the LED but will not show a serial port.

### Breadboard kit (Miuzei)

Find:

- 830-point breadboard  
- Jumper wires (male–male, male–female)  
- Resistors (you will need **10 kΩ** later for DHT22 — brown-black-orange or marked `103`)

### Soil sensor

Three wires / pins typically:

| Label | Meaning |
|-------|---------|
| **VCC** / + | Power |
| **GND** / − | Ground |
| **AOUT** / AO / SIG | Analog output → GPIO34 |

Only the **probe tip** goes in soil/water. Keep the small circuit board dry.

---

## Step 2 — Soldering (only if headers missing)

1. Plug iron in; set ~350 °C for leaded solder (or kit default).  
2. Tin the tip (melt a little solder on it).  
3. Insert male headers into ESP32 holes; rest the board on the breadboard so pins stay straight.  
4. Solder each pin: heat pad + pin 2–3 s → add solder → remove iron.  
5. Cool; check joints look shiny and fill the hole.

**Do not solder the soil sensor to the ESP32.** Use Dupont wires.

If headers are already soldered: skip to Step 3.

---

## Step 3 — Install ESP-IDF (macOS Apple Silicon)

Open **Terminal** and run:

```bash
# Tools
brew install cmake ninja dfu-util ccache python3

# ESP-IDF v5.3 (classic esp32 target)
mkdir -p "$HOME/esp"
cd "$HOME/esp"
git clone -b v5.3.3 --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh esp32
. ./export.sh
idf.py --version
```

Every **new** Terminal window needs:

```bash
. "$HOME/esp/esp-idf/export.sh"
```

Optional — add to `~/.zshrc`:

```bash
alias get_idf='. "$HOME/esp/esp-idf/export.sh"'
```

---

## Step 4 — Get the project and check environment

```bash
cd "$HOME/Karma-Projects/dhartisense"
# or: git clone https://github.com/utpalpatel1993/DhartiSense.git && cd DhartiSense

. "$HOME/esp/esp-idf/export.sh"
chmod +x scripts/*.sh *.sh
./check_env.sh
```

**Success:** prints `IDF_PATH`, `idf.py` version, and firmware path OK.

---

## Step 5 — Build firmware

```bash
cd "$HOME/Karma-Projects/dhartisense"
. "$HOME/esp/esp-idf/export.sh"
./scripts/set_target.sh esp32    # first time only
./build.sh
```

**Success:** ends with `Build OK` / `Project build complete`.

First build can take several minutes.

---

## Step 6 — Connect USB and find the port

1. Plug ESP32 into the Mac with a **data** USB-C cable.  
2. Power LED should light.  
3. Run:

```bash
./scripts/list_ports.sh
```

Example device name: `/dev/cu.usbserial-0001` or `/dev/cu.wchusbserial…`

If **no ports**:

- Try another cable / USB port  
- Hold **BOOT**, tap **EN**, release BOOT (bootloader mode)  
- Install CP2102 driver if macOS still hides the device: [Silicon Labs CP210x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)

---

## Step 7 — Flash without sensors (smoke test)

```bash
./flash_monitor.sh
# or: ./flash_monitor.sh /dev/cu.usbserial-XXXX
```

**Success — you should see something like:**

```
DhartiSense v0.1.0 — Farmer's Friend field node (L1)
...
Sensor task started
```

DHT may fail or show bad values — **OK** (no DHT wired yet).  
Exit monitor: **Ctrl+]**

If flash fails: hold **BOOT**, run `./flash.sh` again, then release BOOT when upload starts.

---

## Step 8 — Wire the soil sensor

Power **off** (unplug USB), then wire:

```
Soil sensor     ESP32
───────────     ─────
VCC      →      3V3
GND      →      GND
AOUT     →      GPIO34   (label "34")
```

Breadboard tip: put ESP32 across the center gap; use the side rails for 3V3 and GND.

```
        [ ESP32 on breadboard ]
  3V3 rail ─── soil VCC
  GND rail ─── soil GND
  pin 34   ─── soil AOUT
```

Firmware already has **second soil channel disabled** (`s_soil_ch2_enabled = false`).

Plug USB back in.

---

## Step 9 — Flash + watch soil readings

```bash
. "$HOME/esp/esp-idf/export.sh"
cd "$HOME/Karma-Projects/dhartisense"
./flash_monitor.sh
```

Look for lines like:

```
SOIL1=2840 SOIL2=-1
```

### Calibration (5 minutes)

| Condition | Action | Write down SOIL1 |
|-----------|--------|------------------|
| Dry | Probe in **air** | e.g. 2800 |
| Wet | Probe tip in **water** or wet soil (electronics dry) | e.g. 1200 |

Then edit `firmware/main/app_config.c`:

```c
static int s_soil_dry_raw = 2800;  /* your dry number */
static int s_soil_wet_raw = 1200;  /* your wet number */
```

Rebuild and flash:

```bash
./build.sh
./flash_monitor.sh
```

**Success:** SOIL1 clearly drops when the tip gets wet.

---

## Step 10 — Multimeter sanity (optional)

With board powered:

| Probe | Expect |
|-------|--------|
| 3V3 ↔ GND | ≈ 3.3 V |
| AOUT ↔ GND | roughly 0–3 V, changes dry vs wet |

---

## Done for this session

You are done when:

1. [ ] ESP-IDF installed (`idf.py --version` works)  
2. [ ] Firmware builds  
3. [ ] Board flashes  
4. [ ] Serial shows `SOIL1` changing dry ↔ wet  
5. [ ] Dry/wet numbers written down  

**Next order when ready:** DHT22 (AM2302) — then wire DATA → GPIO4 + 10 kΩ to 3V3.

---

## Quick command cheat sheet

```bash
. "$HOME/esp/esp-idf/export.sh"
cd "$HOME/Karma-Projects/dhartisense"

./check_env.sh
./scripts/list_ports.sh
./build.sh
./flash_monitor.sh /dev/cu.usbserial-XXXX

# Exit monitor: Ctrl+]
```

---

## Troubleshooting

| Problem | Fix |
|---------|-----|
| No serial port | Data cable; other USB port; CP2102 driver; BOOT+EN |
| Flash timeout | Hold BOOT during flash start |
| `SOIL1` stuck at 0 | Check VCC/GND/AOUT; try sensor VCC on **5V** carefully, confirm AOUT &lt; 3.3 V |
| `SOIL1` never changes | Probe tip in water; swap sensor from the 5-pack |
| Build fails | Re-run `. export.sh`; `./scripts/clean.sh` then `./scripts/set_target.sh esp32` |
| Wrong chip target | Must be classic **esp32**, not s3/c3 |

---

## Related docs

- [BRINGUP_PLAN.md](./BRINGUP_PLAN.md) — inventory & phases  
- [SCHEMATIC.md](./SCHEMATIC.md) — full pin map  
- [scripts/README.md](../scripts/README.md) — all scripts  
- [PRODUCT_VISION.md](./PRODUCT_VISION.md) — full product roadmap  

---

*Written for your current Amazon BOM (ESP32 + Miuzei kit + capacitive soil). Updated 2026-07-15.*
