# Landers

Modulare ESP32-Sensoren im Moonlander-Stil – sowohl für **Home Assistant (ESPHome / MQTT)** als auch als eigenständige **Offline-Version**.

## Projektstruktur

| Ordner | Beschreibung | Ziel-Hardware |
| --- | --- | --- |
| [`esphome/`](esphome/) | **Home Assistant (ESPHome + OTA)** – aktive Smart-Home-Variante mit kabellosen Updates | ESP32 DevKit V1 + SCD40 + 0,96" OLED + LED |
| [`offline/`](offline/) | **Offline CO2-Monitor** – komplett ohne WLAN/HA, mit 3× WS2812B Stufen-Ampel & Touch-Sensor | ESP32-C3 SuperMini + SCD40 + 0,96" OLED + WS2812B + Touch |
| [`mqtt/`](mqtt/) | **Alternative C++/PlatformIO-Firmware** mit MQTT & Home Assistant Auto-Discovery | ESP32 DevKit V1 + SCD40 + 0,96" OLED + LED |
| [`docs/`](docs/) | **Datenblätter, Pinouts & Schaltpläne** (ESP32-C3 SuperMini, WS2812B, LM1117, SMD-LEDs) | Referenz für alle Varianten |

---

## Schnellstart

- **Smart Home mit Home Assistant & OTA:** siehe [`esphome/README.md`](esphome/README.md) und [`esphome/lander-co2.yaml`](esphome/lander-co2.yaml)
- **Standalone Offline-CO2-Ampel (C3 SuperMini):** Ordner `offline/` in VSCode/PlatformIO öffnen – Details in [`offline/README.md`](offline/README.md)
- **Hardware-Referenzen & Pinouts:** siehe [`docs/ESP32-C3-SuperMini-Datasheet.md`](docs/ESP32-C3-SuperMini-Datasheet.md) sowie die PDFs/Bilder in [`docs/`](docs/)
