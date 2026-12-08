# Landers – PlatformIO MQTT-Firmware (Archiv / Alternative)

Ursprüngliche C++/Arduino-Firmware auf Basis von **PlatformIO** mit **MQTT & Home Assistant Auto-Discovery** (Alternative zur ESPHome-Version in [`../esphome/`](../esphome/)).

## Nutzung
1. Den Ordner `mqtt/` als Projekt in VSCode (PlatformIO) öffnen.
2. `include/secrets.example.h` nach `include/secrets.h` kopieren und WLAN-/MQTT-Zugangsdaten eintragen.
3. Umgebung wählen:
   - `lander-co2` – Betrieb mit WLAN + Home Assistant MQTT Auto-Discovery
   - `lander-co2-dryrun` – Lokaler Test ohne WLAN/MQTT
4. **Build (✓)** und **Upload (→)** ausführen.

## Verkabelung (ESP32 DevKit V1)
- **SCD4x:** `SDA = D21`, `SCL = D22`, `3V3`, `GND`
- **0,96" OLED:** `SDA = D18`, `SCL = D19`, `3V3`, `GND`
- **Warn-LED:** `D16` über `220–330 Ω` → LED (`+`) → `GND`
