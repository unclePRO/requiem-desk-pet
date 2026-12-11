# requiem-deskbot

An ESP32 desk companion with a small display that wakes up to its name, meows, animates eyes, and bends your OS to your will.

## Architecture (Split-Brain)

- **ESP32 + OLED Display:** Runs a non-blocking (`millis()`) finite state machine (`IDLE` → `LISTENING` → `ACTING` → `SLEEPING`), renders animated eye states on a small display, and listens for state commands over USB Serial (`UART`) or Wi-Fi.
- **Host Daemon (Linux / Windows):** Captures mic input for wake-word and voice commands, plays audio responses (meow) through a speaker, and triggers OS actions (such as launching Brave) while syncing state back to the ESP32.

## Planned Components

- **Hardware:** ESP32 DevKit, small OLED display (I2C/SPI), microphone, speaker, jumper wires, breadboard
- **Firmware:** Arduino C++ / PlatformIO with non-blocking animation timing
- **Host Agent:** Python daemon for wake-word/command handling, audio playback, and OS automation

## Status

In active build—starting with state machine logic, display animations, and serial/OS command hooks before wiring final mic/speaker hardware.