# Landers – Offline CO2 Monitor

Eigenständige **Offline-Version** für den ESP32 DevKit V1 – komplett **ohne WLAN, ohne MQTT und ohne Home Assistant**. Keine Zugangsdaten (`secrets`) erforderlich, geringer Stromverbrauch (Bluetooth & WLAN aus).

## Funktionen

- **Sensirion SCD40 / SCD41:** Misst alle ~5 Sekunden **CO2 (ppm)**, **Temperatur (°C)** und **Luftfeuchtigkeit (%)** inklusive automatischem Neustart bei kurzem Spannungseinbruch (`Brownout-Recovery`).
- **0,96" SSD1306 OLED (128×64):** Schaltet alle 4 Sekunden automatisch durch **CO2** (`OK` / `LUEFTEN` / `ALARM!`), **Temperatur** und **Luftfeuchtigkeit** (mit Fortschrittsbalken; erkennt Adresse `0x3C` oder `0x3D` automatisch).
- **CO2-Warn-LED (`D16`):** Blinkt beim Start 2× kurz zum Testen, geht ab **1000 ppm** an und unter **950 ppm** wieder aus (Hysterese gegen Flackern).

---

## Verkabelung (ESP32 DevKit V1)

| Bauteil / Pin | ESP32 DevKit V1 Pin | GPIO | Hinweis |
| --- | --- | --- | --- |
| SCD4x `VDD` / `VCC` | `3V3` | – | 3,3 V (kurze Kabel verwenden) |
| SCD4x `GND` | `GND` | – | Masse |
| SCD4x `SDA` | `D21` | `GPIO 21` | I2C Bus 0 (`Wire`) |
| SCD4x `SCL` | `D22` | `GPIO 22` | I2C Bus 0 (`Wire`) |
| OLED `VCC` | `3V3` | – | 3,3 V |
| OLED `GND` | `GND` | – | Masse |
| OLED `SDA` | `D18` | `GPIO 18` | I2C Bus 1 (`Wire1`) |
| OLED `SCL` | `D19` | `GPIO 19` | I2C Bus 1 (`Wire1`) |
| LED Anode (`+`, langes Bein) | `D16` | `GPIO 16` | Über **220–330 Ω Vorwiderstand** |
| LED Kathode (`-`, kurzes Bein) | `GND` | – | Masse |

---

## Bauen & Flashen (VSCode + PlatformIO)

1. Öffne den Unterordner **`offline/`** direkt als Projektordner in VSCode (mit PlatformIO).
2. ESP32 per USB verbinden → **Build (✓)** und **Upload (→)** ausführen.
3. Optional den **Serial Monitor (`115200` Baud)** öffnen, um den I2C-Scanner und Live-Messwerte zu prüfen.

---

## Einstellungen anpassen

Alle wichtigen Werte lassen sich in `include/config.h` anpassen:

- **`CO2_ALERT_HIGH_PPM`** (`1000`) / **`CO2_ALERT_LOW_PPM`** (`950`) – Ein-/Ausschaltschwelle der Warn-LED
- **`CO2_ALARM_PPM`** (`1400`) – Schwelle für `ALARM!` auf dem OLED
- **`OLED_PAGE_INTERVAL_MS`** (`4000`) – Anzeigedauer pro OLED-Seite in Millisekunden
- **`SCD4X_LOW_POWER_MODE`** (`0` = 5 s Takt, `1` = 30 s Stromspar-Takt)
- **`CO2_ALERT_LED_PIN`** (`16`, auf `-1` setzen zum Deaktivieren der LED)
