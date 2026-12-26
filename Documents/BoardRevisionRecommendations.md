# Board Revision Recommendations

Recommended changes for the next revision of the FilthyBot controller PCB (Adafruit HUZZAH32 Feather + Adalogger FeatherWing, two TMC2100 SilentStepSticks on SilentStepStick protectors, 12V motor supply, 5V logic/LED supply).

These recommendations come from bring-up and debugging of the current board (December 2026). See [Findings on the current board](#findings-on-the-current-board) for the evidence behind each one.

## Current pin map

| Signal | GPIO | Notes |
|---|---|---|
| Inner (axis 0) STEP | 14 | Toggles during boot; shared with the Wi-Fi LED in the old saved config |
| Inner (axis 0) DIR | 32 | |
| Outer (axis 1) STEP | 27 | |
| Outer (axis 1) DIR | 15 | Strapping pin; toggles during boot |
| Stepper enable (active low) | 12 | Strapping pin (flash voltage select) |
| Inner homing sensor | 36 | Input only, no internal pull-up |
| Outer homing sensor | 39 | Input only, no internal pull-up |
| LED strip data | 4 | Via R1 (470 Ω), no level shifter |
| Wi-Fi status LED | 13 | Moved from 14 in the saved config |
| SD card (Adalogger) | MOSI 18, MISO 19, SCK 5, CS 21 | |

## Required changes

### 1. Level-shift the homing sensor inputs

- **Problem:** the light-break sensors output about 0.6 V when clear and about 3.9 V when blocked. 3.9 V exceeds the ESP32's 3.3 V input rating, so the input's protection diode clamps it.
- **Change:** on each sensor signal (GPIO 36 and 39), fit a divider: 2.2 kΩ in series from the sensor, 10 kΩ to GND at the ESP32 pin (3.9 V → about 3.2 V, 0.6 V → about 0.5 V). Optionally add 100 nF to GND for noise filtering.
- GPIO 36 and 39 have no internal pull-ups, so the divider also keeps the input at a defined level when a sensor is unplugged.
- **Alternative:** a BSS138-style level shifter (5V high side, 3.3V low side).

### 2. Add a level shifter on the LED data line

- **Problem:** GPIO 4 drives the 5V SK6812 strip with 3.3 V logic through R1 only. The strip typically needs about 0.7 × VDD (about 3.5 V) to read a 1 reliably.
- **Change:** route GPIO 4 into a **74AHCT125** (VCC = 5V, OE tied to GND, 100 nF decoupling). Its output goes through a 330–470 Ω series resistor (the existing R1 can move here) to the LED connector's data pin.

### 3. Stop USB 5V backfeed

- **Problem:** the Feather's USB pin is tied directly to the board's external 5V. With USB and the external 5V on together, the two supplies fight. Right now USB has to stay unplugged whenever the 5V supply is on.
- **Change:** put a Schottky diode (e.g. SS14, pointing toward the Feather) between the board's 5V and the Feather's USB pin, or use an ideal-diode IC, so USB and the external supply can coexist safely.

### 4. Move steppers off boot-sensitive pins

- **Problem:**
  - GPIO 12 is a strapping pin. If it's pulled high at boot, the ESP32 can select 1.8 V flash and fail to boot.
  - GPIO 14 and 15 toggle during boot, which can cause stray steps or direction changes. GPIO 15 is also a strapping pin.
- **Suggested pin map:**

| Signal | Current | New |
|---|---|---|
| Inner STEP | 14 | 27 |
| Inner DIR | 32 | 32 |
| Outer STEP | 27 | 25 |
| Outer DIR | 15 | 26 |
| Stepper enable (active low) | 12 | 17, with a **10 kΩ pull-up to 3.3 V** so the drivers stay off during boot |
| Inner homing | 36 | 36 (with divider) |
| Outer homing | 39 | 39 (with divider) |
| LED data | 4 | 4 (through the 74AHCT125) |
| Wi-Fi LED | 13 | 13 |
| SD card | 18/19/5/21 | unchanged |

- Before finalising, check these pins against the Adalogger's SD chip-select and RTC (I2C 22/23) connections.
- **Firmware:** update the pins in the robot's saved settings (`/postsettings`) and in the `SandTableScaraMatt` preset in [RobotConfigurations.cpp](../PlatformIO/src/RobotConfigurations.cpp).

## Strongly recommended

### 5. LED power

- Add a fuse or polyfuse (5–10 A, sized for normal brightness) on the LED 5V feed.
- Add 1000 µF bulk capacitance at the LED connector.
- Add a second 2-pin connector on the board for the strip's far-end power feed, so both ends come from the same supply and the same ground point. This replaces the current external feed cable, which has an unidentified inline component.

### 6. Grounding and power layout

- Use a solid ground plane.
- Separate the motor 12V return current from the logic and LED returns, joining them at a single point near the supply input.
- Use thick traces or copper pours for 12V and 5V.

### 7. Driver sockets and test points

- Use machined-pin sockets for the drivers and protectors. A poorly seated outer driver lost its DIR signal during debugging.
- Add test pads for STEP, DIR and EN on each driver so they can be probed without touching the modules.

### 8. Microstep configuration

- Keep JP1/JP4 or hard-wire them for 16 microsteps (no jumpers, the current setting), and label the setting on the silkscreen.
- The firmware assumes 9600 steps per arm revolution: 200 steps × 16 microsteps × 3:1 pulley.

## Optional upgrades

- **TMC2209 drivers with UART:** a footprint and UART line would give quieter operation, software-set current and microstepping, and possibly sensorless homing.
- **A 12V→5V buck converter** on the board, to run from one supply. The LEDs stay on 5V.
- **Input protection:** reverse-polarity protection and a TVS diode on the 12V input.
- **Connectors:** keyed JST connectors labelled on the silkscreen (inner, outer, LED, homing) so nothing can be plugged in backwards.

## Retrofits for the current board

These can be added to the current board without a new revision:

- Item 1: dividers on the homing sensor inputs.
- Item 2: a 74AHCT125 on a small breakout, or as a quick test, feed the **first LED's** 5V through a 1N4001-type diode so it accepts 3.3 V data.
- Item 3: the USB backfeed diode.
- Item 5: the LED fuse and capacitor.

Item 4 (moving pins) needs cut traces and wires, so it's better left for the new revision.

## Findings on the current board

| Issue | Cause | Status |
|---|---|---|
| Stray step pulses on the inner axis | GPIO 14 used for both inner STEP and the Wi-Fi LED | Fixed in the saved config (Wi-Fi LED moved to GPIO 13) |
| Outer arm wiggled instead of turning | Bad pin in the outer motor's connector | Repaired |
| One axis moved 4× too far | A faulty TMC2100 stuck at 4 microsteps | Driver replaced |
| Outer arm turned the same way for every move | DIR signal not reaching a poorly seated outer driver | Reseated |
| Homing checks inverted | Firmware compared the MIN endstop to the MAX endstop's active level | Fixed in firmware (commit `5cccd80`); saved homing sequence updated |
| Outer arm tip not centred after homing | Sensor position offset | Saved homing sequence moves 176 steps clockwise after homing (`B-176`) |
| Homing sensors output about 3.9 V | Sensors powered from 5V | Open; see item 1 |
| LED strip random flashes | 3.3 V data on a 5V strip, the output method, and a local fault at about LED 21 | Strip disconnected until the board update; see items 2 and 5 |

### LED strip notes

- **Strip:** 127 LEDs on a 26.5" ring, so about 60 LEDs/m. The firmware drives it as SK6812 RGBW (GRBW byte order) at 5V.
- **Output method tests:**

| NeoPixelBus method | Result |
|---|---|
| `NeoEsp32I2s0X8Sk6812Method` (original parallel I2S) | Most random flashes |
| `NeoEsp32Rmt0Sk6812Method` (RMT) | Better, but LEDs from 30 onward were garbage at times |
| `NeoEsp32I2s0Sk6812Method` (single-channel I2S) | Best: one brief flash each time the meteor first reaches LED 21 |

- **LED 21:** the remaining flash, at LED 21 only, points to a local joint or LED fault there. Press-test it, then reflow, bridge or replace it.
- **Replacement strip:** stay with a **5V SK6812 RGBW (GRBW), 60 LEDs/m** strip. It needs no firmware changes. Buy a 3 m or 5 m reel: 2.12 m won't fit on a 2 m reel, and the leftover gives spares.
