# Requiem Desk Pet

An ESP32 desk companion with an animated cat face on a small OLED. Named after a JoJo Stand: it sleeps, wakes up, blinks, and (eventually) answers when you call its name and does things on your computer.

This is a learning project: embedded C++ on the ESP32, state machines, audio, and a Python host that does the thinking. It is built one small phase at a time.

## Status

Phase 0 is done. Phase 1 (face and states) is in progress.

- [x] ESP32 flashing from VS Code with PlatformIO
- [x] SSD1306 OLED over I2C, centered Cartesian coordinate helpers
- [x] Animated eyes with a non-blocking blink timer (`millis()`)
- [ ] State machine: `SLEEP`, `WAKE`, `IDLE`, `LISTEN`, `MEOW`
- [ ] Button input to wake the cat
- [ ] Cat-like face (ears, slit pupils, nose, whiskers)

## Hardware

| Part | Notes |
|---|---|
| ESP32 DevKit V1 (30 pin, CP2102) | 2.4 GHz Wi-Fi only |
| 0.96" 128x64 I2C OLED (SSD1306) | I2C address `0x3C` |
| 4-pin tactile button | planned wake button |
| Breadboard and jumper wires | |
| INMP441 I2S microphone, MAX98357A amp, small speaker | planned, not wired yet |

### Wiring

| OLED pin | ESP32 pin |
|---|---|
| VCC | 3V3 (not VIN) |
| GND | GND |
| SDA | GPIO21 |
| SCL / SCK | GPIO22 |

| Button | ESP32 pin |
|---|---|
| one leg | GPIO18 |
| opposite leg | GND |

The button is read with `INPUT_PULLUP`, so a press reads `LOW`.

## Build and upload

Requires VS Code with the PlatformIO extension (or the `pio` CLI).

```
pio run                  # build
pio run -t upload        # flash the board
pio device monitor       # serial monitor at 115200 baud
```

On Linux the serial port needs permission. Add your user to the group that owns `/dev/ttyUSB0` (usually `dialout`), then log out and back in:

```
sudo usermod -aG dialout $USER
```

If the upload hangs on "Connecting......", hold the BOOT button on the board until it starts.

## Project structure

```
platformio.ini        board, framework, libraries, build flags (-Isrc)
src/
  main.cpp            setup() and loop() only
  config.h            shared defines
  face/               Face class: eyes, blink, timing
  utils/              coordinate helpers (center-origin Cartesian to screen)
```

Includes are written relative to `src/`, for example `#include "face/Face.h"`.

## Architecture (planned)

- **ESP32 firmware** draws the face and runs a non-blocking state machine. `loop()` stays fast: each pass checks timers and inputs, and never waits with `delay()` for long.
- **Host (Python)** handles speech-to-text, command understanding, and OS actions such as launching an app from a strict whitelist.
- **Open decision:** whether audio is captured and played on the ESP32 (I2S mic and speaker) or on the host computer.

## Roadmap

| Phase | Goal |
|---|---|
| 0 | OLED, eyes, blink |
| 1 | Face and state machine, button wake, cat-like drawing |
| 2 | Wi-Fi, a Python server, a small agent that runs whitelisted actions |
| 3 | Speaker, then microphone (I2S) |
| 4 | Push-to-talk voice commands |
| 5 | Wake word ("Requiem") |
| 6 | LLM with tool calling, and memory |
| 7 | Soldering, enclosure, running the server 24/7 as a service |

## Security notes

- Wi-Fi credentials, API keys and tokens go in `src/secrets.h`, which is gitignored. Do not commit them.
- The host agent only runs actions from a fixed whitelist. It never executes arbitrary shell commands from speech or from an LLM.
- Keep the server on the local network and require a shared token from the device.