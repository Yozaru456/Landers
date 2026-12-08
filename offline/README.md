# Landers – Offline CO2 Monitor (ESP32-C3 SuperMini)

Eigenständige **Offline-Version** komplett **ohne WLAN, ohne MQTT und ohne Home Assistant**. Standard-Umgebung ist der **ESP32-C3 SuperMini** (`lander-co2-c3-supermini`); der klassische ESP32 DevKit V1 bleibt als zweites Profil (`lander-co2-esp32dev`) ebenfalls erhalten.

## Funktionen

- **Sensirion SCD40 / SCD41:** Misst alle ~5 Sekunden **CO2 (ppm)**, **Temperatur (°C)** und **Luftfeuchtigkeit (%)** inkl. automatischer Brownout-/IDLE-Recovery.
- **0,96" SSD1306 OLED (128×64):** Teilt sich den I2C-Bus mit dem SCD4x (`0x3C` bzw. `0x3D` vs. `0x62`) und wechselt alle 4 Sekunden automatisch durch **CO2** (`OK` / `LUEFTEN` / `ALARM!`), **Temperatur** und **Luftfeuchtigkeit**.
- **3× WS2812B / NeoPixel RGB-LEDs (`GPIO 10`, Stufen-CO2-Ampel):**
  - Start-Selbsttest: **1× Grün → 2× Lila → 3× Rot**
  - Aufwärmphase: **1 LED** sanft **Blau**
  - **< 1000 ppm (OK):** **1 LED Grün**
  - **1000 – 1300 ppm (Lüften):** **2 LEDs Lila**
  - **> 1300 ppm (Alarm):** **alle 3 LEDs Rot**
  - Mit `10 ppm` Hysterese gegen Flackern.
- **Touch-Sensor (`GPIO 1`, z. B. TTP223):**
  - **Kurz antippen:** Sofort zur nächsten OLED-Seite springen (weckt auch aus dem Nachtmodus).
  - **Gedrückt halten (~1,2 s):** **Nachtmodus** ein/aus (OLED & alle 3 LEDs komplett aus, Sensor misst im Hintergrund weiter).

---

## Verkabelung (ESP32-C3 SuperMini)

| Bauteil / Pin | C3 SuperMini Pin | Hinweis |
| --- | --- | --- |
| Externer `LM1117T-3,3` `VIN` (Pin 3) | **`5V`** | + `50–100 µF` Elko gegen `GND` |
| SCD4x `VDD` & OLED `VCC` | **`3,3 V` vom LM1117 (Pin 2)** | + `100 µF` Elko gegen `GND` (entlastet C3-LDO!) |
| Alle `GND` (C3, LM1117, SCD4x, OLED, LEDs, Touch) | **`GND`** | gemeinsame Masse |
| SCD4x `SDA` & OLED `SDA` | **`GPIO 20`** | gemeinsamer I2C-Bus (`Wire`, fest `100 kHz`) |
| SCD4x `SCL` & OLED `SCL` | **`GPIO 21`** | gemeinsamer I2C-Bus (`Wire`) |
| WS2812B `5V` / `VDD` | **`5V`** | direkt vom USB-`5V`-Pin des C3 SuperMini |
| WS2812B `DIN` (1. LED) | **`GPIO 10`** | über **`330 Ω`** Widerstand in Reihe (Pfeilrichtung beachten!) |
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

- **`CO2_WARN_HIGH_PPM`** (`1000`) / **`CO2_WARN_LOW_PPM`** (`990`) – Schwelle für **2 LEDs Lila**
- **`CO2_ALARM_HIGH_PPM`** (`1300`) / **`CO2_ALARM_LOW_PPM`** (`1290`) – Schwelle für **3 LEDs Rot**
- **`NEOPIXEL_BRIGHTNESS`** (`60`, `0–255`) – Helligkeit der WS2812B-LEDs
- **`NEOPIXEL_ORDER_RGB`** (`0` = GRB für WS2812B, `1` = RGB für PL9823)
- **`OLED_PAGE_INTERVAL_MS`** (`4000`) – Zeit pro OLED-Seite in ms
- **`TOUCH_ACTIVE_HIGH`** (`1` für TTP223; auf `0` ändern, falls dein Touch-Modul `LOW` bei Berührung liefert)
- **`TOUCH_LONG_PRESS_MS`** (`1200`) – Haltedauer für den Nachtmodus
- **`SCD4X_LOW_POWER_MODE`** (`0` = 5 s Takt, `1` = 30 s Stromspar-Takt)

---

## Datenblätter & Pinouts
Alle Pinout-Bilder, Schaltpläne und PDF-Datenblätter (ESP32-C3 SuperMini, WS2812B, LM1117) liegen zentral unter [`../docs/`](../docs/) (Übersicht: [`../docs/ESP32-C3-SuperMini-Datasheet.md`](../docs/ESP32-C3-SuperMini-Datasheet.md)).
