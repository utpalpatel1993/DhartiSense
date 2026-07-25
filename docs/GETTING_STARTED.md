# DhartiSense — Full Getting Started Guide

Complete bench bring-up for **Farmer's Friend** field node (L1) with your full v1 kit.

**Goal:** Flash the ESP32, then add sensors in order until serial shows air + soil readings. RS485 NPK is wired last (firmware Modbus still stubbed until we implement it).

| Doc | Use |
|-----|-----|
| **This guide** | Do this first — step by step |
| [SCHEMATIC.md](./SCHEMATIC.md) | Pin reference |
| [PRODUCT_VISION.md](./PRODUCT_VISION.md) | Full product roadmap |
| [scripts/README.md](../scripts/README.md) | Build / flash commands |

**Repo:** https://github.com/utpalpatel1993/DhartiSense  
**Local path:** `~/Karma-Projects/dhartisense`

---

## 1. Your complete BOM (what you have)

| # | Item | Role |
|---|------|------|
| 1 | **ELEGOO ESP32 DevKit** (USB-C, ESP-WROOM-32) | Main MCU — headers already on board (no soldering) |
| 2 | **Miuzei breadboard kit** | Breadboard, jumpers, **10 kΩ** resistor, LEDs |
| 3 | **Capacitive soil moisture sensor** | Analog soil moisture → GPIO34 |
| 4 | **DHT22 (AM2302)** | Ambient **air** temperature + humidity → GPIO4 |
| 5 | **MAX485 TTL ↔ RS485 module** | Bridge ESP32 UART to Modbus bus |
| 6 | **RS485 7-in-1 soil probe** | Soil moisture, temp, pH, EC, NPK |
| 7 | Soldering iron kit | Optional — not needed for breadboard bring-up |
| 8 | Digital multimeter | Voltage / continuity checks |

### Still need (buy if missing)

| Item | Why |
|------|-----|
| **USB-C data cable** | Flash the ESP32 (charge-only cables fail) |
| **5–12 V DC adapter** (1 A+) | Power the RS485 probe (usually **not** from ESP32 3.3 V) |

### Not needed yet

Solar panel, Raspberry Pi gateway, mobile app, LTE modem.

**3D-print fixtures** (cradle, DHT cage, soil keeper, enclosure, stake): [../mechanical/README.md](../mechanical/README.md)

---

## 2. How the sensors differ (read this)

| Sensor | What it measures | Where |
|--------|------------------|--------|
| **DHT22** | Air temperature + air humidity | Above ground |
| **Capacitive soil** | Soil moisture (simple analog) | In soil |
| **RS485 7-in-1** | Soil moisture, soil temp, pH, EC, NPK | In soil |

The RS485 probe’s “temp/humidity” are **soil** readings. **Keep the DHT22** for air / greenhouse climate.

---

## 3. Master wiring map (ESP32 pins)

Matches `firmware/main/app_config.c`:

| ESP32 pin | Connects to |
|-----------|-------------|
| **3V3** | DHT22 VCC, capacitive soil VCC, MAX485 VCC* |
| **GND** | All sensor GND + probe supply GND (common ground) |
| **GPIO4** | DHT22 DATA (+ **10 kΩ** to 3V3) |
| **GPIO34** | Capacitive soil AOUT |
| **GPIO17** | MAX485 DI (ESP TX) |
| **GPIO16** | MAX485 RO (ESP RX) |
| **GPIO18** | MAX485 DE **and** RE (tie together) |
| USB-C | Laptop power + flash |

\* Prefer a MAX485 module that runs at **3.3 V**. If the module is 5 V–only, see §8 notes.

```
                    USB-C ─── ESP32 DevKit
                                 │
              ┌──────────────────┼──────────────────┐
              │                  │                  │
           DHT22            Soil (cap)          MAX485
           VCC→3V3          VCC→3V3             VCC→3V3
           GND→GND          GND→GND             GND→GND
           DATA→GPIO4       AOUT→GPIO34         DI→GPIO17
           +10k→3V3                             RO→GPIO16
                                                 DE+RE→GPIO18
                                                      │
                                                   A / B
                                                      │
                                              RS485 7-in-1 probe
                                              VCC → 5–12 V adapter
                                              GND → common GND
```

---

## 4. Bring-up order (do not skip)

Wire and test **one layer at a time**. Do not connect the RS485 probe until Phase 4.

| Phase | What you add | Success looks like |
|-------|--------------|--------------------|
| **0** | Software only | ESP-IDF + firmware builds |
| **1** | ESP32 on USB | Flash works; serial banner |
| **2** | Capacitive soil | `SOIL1` changes dry ↔ wet |
| **3** | DHT22 + 10 kΩ | `T=` and `H=` look real |
| **4** | MAX485 + RS485 probe + 5–12 V | Wiring done; values still `NA` until Modbus coded |
| **5** | (Later) Modbus driver | `N= P= K= pH= EC=` populated |

---

## 5. Phase 0 — Install tools (Mac)

### 5.1 One-time Homebrew deps

```bash
brew install cmake ninja dfu-util ccache python3
```

### 5.2 ESP-IDF v5.3 (if not already installed)

```bash
mkdir -p "$HOME/esp"
cd "$HOME/esp"
# Skip clone if folder already exists:
#   test -d esp-idf || git clone -b v5.3.3 --recursive https://github.com/espressif/esp-idf.git
cd esp-idf
./install.sh esp32
. ./export.sh
idf.py --version
```

**Every new Terminal window:**

```bash
. "$HOME/esp/esp-idf/export.sh"
```

Optional alias in `~/.zshrc`:

```bash
alias get_idf='. "$HOME/esp/esp-idf/export.sh"'
```

### 5.3 Project check

```bash
cd ~/Karma-Projects/dhartisense
chmod +x scripts/*.sh *.sh
./check_env.sh
./scripts/set_target.sh esp32   # first time only
./build.sh
```

**Success:** `Build OK` / `Project build complete`.

---

## 6. Phase 1 — Flash ESP32 (no sensors)

1. Plug ESP32 into Mac with a **data** USB-C cable.  
2. Find the port:

```bash
. "$HOME/esp/esp-idf/export.sh"
cd ~/Karma-Projects/dhartisense
./scripts/list_ports.sh
```

Example: `/dev/cu.usbserial-0001` or `/dev/cu.wchusbserial…`

3. Flash + monitor:

```bash
./flash_monitor.sh
# or: ./flash_monitor.sh /dev/cu.usbserial-XXXX
```

**Success:**

```
DhartiSense v0.1.0 — Farmer's Friend field node (L1)
Sensor task started
```

Exit monitor: **Ctrl+]**

### Flash troubleshooting

| Problem | Fix |
|---------|-----|
| No serial port | Data cable; other USB port; [CP210x driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) |
| Flash timeout | Hold **BOOT**, start flash, then release **BOOT** |
| Charge-only cable | Power LED on, no `/dev/cu.*` — replace cable |

---

## 7. Phase 2 — Capacitive soil sensor

**Unplug USB first.**

```
Soil sensor     ESP32
───────────     ─────
VCC      →      3V3
GND      →      GND
AOUT     →      GPIO34
```

Keep the **electronics PCB dry**; only the probe tip goes in soil/water.

Plug USB back in:

```bash
. "$HOME/esp/esp-idf/export.sh"
cd ~/Karma-Projects/dhartisense
./flash_monitor.sh
```

Look for `SOIL1=....` (second channel is off: `SOIL2=-1`).

| Condition | Action | Typical SOIL1 |
|-----------|--------|----------------|
| Dry | Probe in **air** | Higher (~2500–3500) |
| Wet | Tip in **water** or wet soil | Lower (~1000–1800) |

Write both numbers down. Later edit in `firmware/main/app_config.c`:

```c
static int s_soil_dry_raw = 2800;  /* your dry */
static int s_soil_wet_raw = 1200;  /* your wet */
```

Then `./build.sh && ./flash_monitor.sh`.

**Multimeter (optional):** AOUT ↔ GND ≈ 0–3 V and changes dry/wet.

If `SOIL1` stuck at 0: reseat wires; try another sensor from the pack; some modules need 5 V on VCC — if you try that, confirm AOUT stays **under 3.3 V** before GPIO34.

---

## 8. Phase 3 — DHT22 (AM2302)

**Unplug USB.** Leave soil connected.

```
DHT22          ESP32
─────          ─────
VCC     →      3V3
GND     →      GND
DATA    →      GPIO4
               10 kΩ between DATA and 3V3
```

Find **10 kΩ** in the Miuzei kit (often marked `103`, or brown-black-orange).

```
  3V3 ────┬──── DHT22 VCC
          │
         10kΩ
          │
  GPIO4 ──┴──── DHT22 DATA
  GND ───────── DHT22 GND
```

Keep DHT wires short (&lt; ~20 cm).

Flash/monitor again. **Success:**

```
T=24.3C H=58.2% SOIL1=2100 SOIL2=-1 N=NA P=NA K=NA pH=NA EC=NA
```

`T` / `H` should be plausible room values. Occasional DHT timeouts are normal; wait a few cycles.

---

## 9. Phase 4 — MAX485 + RS485 7-in-1 probe

Do this only after Phase 2 + 3 look good.

### 9.1 Power architecture

```
Laptop USB ──► ESP32 (5 V in → 3.3 V logic)
Wall adapter ──► RS485 probe VCC (5–12 V per label)
                 │
                 └── GND tied to ESP32 GND (one common ground)
```

**Do not** power a 12 V probe from ESP32 3.3 V / 5 V pins.

### 9.2 MAX485 ↔ ESP32

```
MAX485          ESP32
──────          ─────
VCC      →      3V3
GND      →      GND
DI       →      GPIO17
RO       →      GPIO16
DE       →      GPIO18
RE       →      GPIO18   ← short DE and RE with a jumper
A        →      Probe A (or D+)
B        →      Probe B (or D−)
```

### 9.3 Probe ↔ power + bus

```
Probe VCC / +   →   5–12 V adapter (+)
Probe GND / −   →   common GND
Probe A         →   MAX485 A
Probe B         →   MAX485 B
```

Check your probe silk/manual for exact wire colors.

### 9.4 Logic level warning

| Situation | Action |
|-----------|--------|
| MAX485 runs happily on **3.3 V** | Prefer this |
| MAX485 needs **5 V** | Power module from ESP32 **5V** pin if available; put a **voltage divider** on RO → GPIO16 (e.g. 10 kΩ + 20 kΩ) so ESP RX never sees 5 V |

### 9.5 What serial will show today

Firmware RS485 driver is still a **stub**. After wiring you will still see:

```
N=NA P=NA K=NA pH=NA EC=NA
```

That is expected. Wiring Phase 4 prepares hardware; **software comes next**.

Default Modbus settings in config (confirm in probe manual):

- Baud: **9600**
- UART: TX17 / RX16 / DE+RE18
- Address: often **0x01**

To enable after the driver is written: set `s_rs485_enabled = true` in `app_config.c`.

---

## 10. Session checklist

| # | Task | Done |
|---|------|------|
| 1 | ESP-IDF installed; `idf.py --version` works | ☐ |
| 2 | `./build.sh` succeeds | ☐ |
| 3 | ESP32 flashes; banner in monitor | ☐ |
| 4 | Soil wired; `SOIL1` dry ≠ wet | ☐ |
| 5 | Soil dry/wet numbers written down | ☐ |
| 6 | DHT22 + 10 kΩ; `T=` / `H=` OK | ☐ |
| 7 | 5–12 V adapter ready for probe | ☐ |
| 8 | MAX485 + probe wired; common GND | ☐ |
| 9 | Ask for Modbus driver implementation | ☐ |

---

## 11. Command cheat sheet

```bash
. "$HOME/esp/esp-idf/export.sh"
cd ~/Karma-Projects/dhartisense

./check_env.sh
./scripts/list_ports.sh
./build.sh
./flash_monitor.sh
# or: ./flash_monitor.sh /dev/cu.usbserial-XXXX

# Exit monitor: Ctrl+]
./scripts/clean.sh          # if build is corrupted
./scripts/set_target.sh esp32
```

---

## 12. Safety

- Unplug USB before changing wires.  
- Never short **3V3** to **5V** or **GND**.  
- Capacitive + RS485 probe tips can get wet; **keep modules/PCBs dry**.  
- Common-ground the probe supply carefully; check polarity on the adapter.  
- Soldering iron not required for this breadboard build.

---

## 13. After everything is wired

1. Confirm DHT + capacitive soil on serial.  
2. Leave RS485 physically connected.  
3. Message in chat: *“ready for Modbus”* (attach probe model / photo of label if you have it).  
4. We implement `rs485_npk.c`, then enable `s_rs485_enabled`.

Longer product roadmap (Pi gateway, app, cloud AI): [PRODUCT_VISION.md](./PRODUCT_VISION.md).

---

*Full kit guide — ESP32, breadboard, capacitive soil, DHT22, MAX485, RS485 7-in-1. Updated 2026-07-17.*
