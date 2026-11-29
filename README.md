# Smart Diffuser / Humidifier

ESP32 firmware for a **smart fragrance diffuser / humidifier**. It reads the ambient temperature and humidity, runs selectable operating modes, and is controlled over **Bluetooth** — with the chosen mode saved so it survives power cycles.

---

## What it does

- Reads **temperature & humidity** from a DHT22 sensor (`GPIO19`).
- Runs selectable **operating modes** (e.g. continuous / interval / humidity-driven misting).
- Accepts commands over **Bluetooth Serial** (pair and send from a phone/app).
- Persists the selected **mode in EEPROM**, so it restores after a reboot.

## Hardware

| Component | Detail |
|-----------|--------|
| MCU | ESP32 (Bluetooth) |
| Sensor | DHT22 temp/humidity (`GPIO19`) |
| Control | Bluetooth Serial |
| Storage | EEPROM (mode) |
| Output | Diffuser/humidifier driver (relay/MOSFET) |

## Libraries

`DHT`, `EEPROM`, `BluetoothSerial` (ESP32 core).

## Project structure

```
Smart_Diffuser_Humidifier.ino   Firmware: sensor reads, mode logic,
                                Bluetooth control, EEPROM persistence
```

## Getting started

1. Open `Smart_Diffuser_Humidifier.ino` in the Arduino IDE (ESP32 board support) or PlatformIO.
2. Install the `DHT` library.
3. Wire the DHT22 to `GPIO19` and your diffuser/humidifier driver output.
4. Upload, then pair over Bluetooth and send mode commands.

## Notes

- Part of the BeeMultiscent / smart-scenting line of work.
- Tune the humidity thresholds and mode timings to your hardware.

---

© MwarandusLab. All rights reserved.
