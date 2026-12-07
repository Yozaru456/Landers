# Landers – Offline CO2 Monitor (ESP32-C3 SuperMini)

Eigenständige **Offline-Version** komplett **ohne WLAN, ohne MQTT und ohne Home Assistant**. Standard-Umgebung ist der **ESP32-C3 SuperMini** (`lander-co2-c3-supermini`); der klassische ESP32 DevKit V1 bleibt als zweites Profil (`lander-co2-esp32dev`) ebenfalls erhalten.

## Funktionen

- **Sensirion SCD40 / SCD41:** Misst alle ~5 Sekunden **CO2 (ppm)**, **Temperatur (°C)** und **Luftfeuchtigkeit (%)** inkl. automatischer Brownout-/IDLE-Recovery.
- **0,96" SSD1306 OLED (128×64):** Teilt sich den I2C-Bus mit dem SCD4x (`0x3C` bzw. `0x3D` vs. `0x62`) und wechselt alle 4 Sekunden automatisch durch **CO2** (`OK` / `LUEFTEN` / `ALARM!`), **Temperatur** und **Luftfeuchtigkeit**.
- **Common-Anode RGB-LED (CO2-Ampel):**
  - Start-Selbsttest: **Rot → Grün → Blau**
  - Aufwärmphase: sanftes **Blau**
  - **< 1000 ppm:** **Grün**
  - **1000 – 1300 ppm:** **Lila** *(Lüften!)*
  - **> 1300 ppm:** **Rot** *(Alarm!)*
  - Mit `50 ppm` Hysterese gegen Flackern.
- **Touch-Sensor (`GPIO 1`, z. B. TTP223):**
  - **Kurz antippen:** Sofort zur nächsten OLED-Seite springen (weckt auch aus dem Nachtmodus).
  - **Gedrückt halten (~1,2 s):** **Nachtmodus** ein/aus (OLED & RGB-LED komplett aus, Sensor misst im Hintergrund weiter).

---

## Verkabelung (ESP32-C3 SuperMini)

| Bauteil / Pin | C3 SuperMini Pin | Hinweis |
| --- | --- | --- |
| SCD4x `VDD` & OLED `VCC` | **`3V3`** | gemeinsame 3,3 V Versorgung (kurze Kabel!) |
| SCD4x `GND` & OLED `GND` | **`GND`** | gemeinsame Masse |
| SCD4x `SDA` & OLED `SDA` | **`GPIO 20`** | gemeinsamer I2C-Bus (`Wire`), da USB nativ läuft |
| SCD4x `SCL` & OLED `SCL` | **`GPIO 21`** | gemeinsamer I2C-Bus (`Wire`) |
| RGB-LED Pin 4 (`+`, Common Anode) | **`3V3`** | Ecke mit grünem Dreieck (siehe `led-tricolor-rgb-pinout.jpg`) |
| RGB-LED **Rot** (Pin 1) | **`GPIO 3`** | über **150–220 Ω** Vorwiderstand (active-LOW) |
| RGB-LED **Grün** (Pin 2) | **`GPIO 4`** | über **68–150 Ω** Vorwiderstand (active-LOW) |
| RGB-LED **Blau** (Pin 3) | **`GPIO 5`** | über **68–100 Ω** Vorwiderstand (active-LOW) |
| Touch-Sensor `VCC` / `GND` | **`3V3`** / **`GND`** | z. B. TTP223 |
| Touch-Sensor `I/O` (`SIG`) | **`GPIO 1`** | Standard `TOUCH_ACTIVE_HIGH=1` |

---

## Bauen & Flashen (VSCode + PlatformIO)

1. Öffne den Unterordner **`offline/`** in VSCode (mit PlatformIO).
2. Unten in PlatformIO ist standardmäßig **`lander-co2-c3-supermini`** gewählt (für das ältere Board einfach `lander-co2-esp32dev` wählen).
3. C3 SuperMini per USB-C anschließen → **Build (✓)** → **Upload (→)** → optional **Serial Monitor (`115200` Baud)**.

*(Tipp beim ersten Upload auf dem C3 SuperMini, falls der Port nicht erkannt wird: `BOOT`-Taste gedrückt halten, kurz `RST` tippen, `BOOT` loslassen, dann Upload starten.)*

---

## Einstellungen anpassen (`include/config.h`)

- **`CO2_WARN_HIGH_PPM`** (`1000`) / **`CO2_WARN_LOW_PPM`** (`950`) – Schwelle für **Lila**
- **`CO2_ALARM_HIGH_PPM`** (`1300`) / **`CO2_ALARM_LOW_PPM`** (`1250`) – Schwelle für **Rot**
- **`OLED_PAGE_INTERVAL_MS`** (`4000`) – Zeit pro OLED-Seite in ms
- **`TOUCH_ACTIVE_HIGH`** (`1` für TTP223; auf `0` ändern, falls dein Touch-Modul `LOW` bei Berührung liefert)
- **`TOUCH_LONG_PRESS_MS`** (`1200`) – Haltedauer für den Nachtmodus
- **`SCD4X_LOW_POWER_MODE`** (`0` = 5 s Takt, `1` = 30 s Stromspar-Takt)
