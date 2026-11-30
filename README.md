# Landers

Group of different sensors in a Moonlander style with Home Assistant integration (ESP32 + PlatformIO + MQTT Auto-Discovery).

## Architektur

Das Projekt ist modular aufgebaut, damit weitere "Lander" (z. B. Licht, Bodenfeuchte, Bewegung, Luftqualität) einfach ergänzt werden können:

- `platformio.ini` – Gemeinsame Basis (`[lander_base]`) und eigene Build-Umgebungen pro Lander (aktuell `[env:lander-co2]`).
- `include/config.h` – Pinbelegung, Profile, Intervalle und Sensor-Flags.
- `include/secrets.h` – Deine lokalen WLAN- und MQTT-Zugangsdaten (in `.gitignore`, wird nicht ins Git committed; Vorlage in `include/secrets.example.h`).
- `src/core/WifiManager.*` – Nicht-blockierende WLAN-Verbindung mit Auto-Reconnect.
- `src/core/HaMqttClient.*` – MQTT-Client mit Last-Will (`online`/`offline`) und Home Assistant MQTT Auto-Discovery (inkl. automatischer Neu-Anmeldung nach HA-Neustart).
- `src/core/SensorBase.h` – Einheitliches Interface für alle Sensormodule.
- `src/sensors/Scd4xSensor.*` – Sensirion SCD40 / SCD41 Modul (CO2, Temperatur, Luftfeuchtigkeit).

---

## Verkabelung (Lander CO2 – ESP32 DevKit V1 + SCD4x + 0,96" OLED + Warn-LED)

| Bauteil / Pin | ESP32 DevKit V1 Pin | GPIO | Hinweis |
| --- | --- | --- | --- |
| SCD4x `VDD` / `VCC` | `3V3` | – | 3,3 V Versorgung (kurze Kabel!) |
| SCD4x `GND` | `GND` | – | Masse |
| SCD4x `SDA` | `D21` | `GPIO 21` | I2C Bus 0 (`Wire`) |
| SCD4x `SCL` | `D22` | `GPIO 22` | I2C Bus 0 (`Wire`) |
| OLED `VCC` | `3V3` | – | 3,3 V Versorgung |
| OLED `GND` | `GND` | – | Masse |
| OLED `SDA` | `D18` | `GPIO 18` | I2C Bus 1 (`Wire1`) |
| OLED `SCL` | `D19` | `GPIO 19` | I2C Bus 1 (`Wire1`) |
| LED Anode (`+`, langes Bein) | `D16` | `GPIO 16` | Über **220–330 Ω Vorwiderstand** |
| LED Kathode (`-`, kurzes Bein) | `GND` | – | Masse |

*(Die Pins können bei Bedarf jederzeit in `platformio.ini` unter `build_flags` angepasst werden.)*

---

## Trockenübung (ohne WLAN & Home Assistant)

Die Standard-Umgebung ist aktuell auf **`lander-co2-dryrun`** gestellt (`ENABLE_NETWORK=0`), sodass du Sensor + LED sofort ohne WLAN/MQTT testen kannst:

1. In VSCode unten in der PlatformIO-Leiste **`lander-co2-dryrun`** prüfen, dann **Build** (✓) und **Upload** (→) starten.
2. **Serial Monitor (`115200` Baud)** öffnen:
   - Beim Start blinkt die LED an `D16` **2x kurz** als Selbsttest.
   - Der I2C-Scanner meldet `[I2C] Found device at 0x62 (Sensirion SCD40/SCD41)`.
   - Alle ~5 Sekunden erscheinen CO2, Temperatur und Luftfeuchtigkeit.
3. **Testen:** Kurz Richtung Sensor ausatmen – sobald der CO2-Wert **≥ 1000 ppm** erreicht, geht die LED an `D16` an (`[LED] CO2 HIGH ... -> LED ON`). Fällt der Wert wieder unter **950 ppm**, geht sie wieder aus (Schwellwerte in `include/config.h` anpassbar).

Sobald die Trockenübung läuft, wechselst du in PlatformIO einfach auf **`lander-co2`** für die Home-Assistant-Anbindung (die Warn-LED bleibt dort ebenfalls aktiv).

---

## Einrichtung für Home Assistant in VSCode & PlatformIO

1. **Zugangsdaten eintragen:**
   Öffne `include/secrets.h` (falls nicht vorhanden, kopiere `include/secrets.example.h` nach `include/secrets.h`) und trage dein **2,4-GHz-WLAN** sowie die IP-Adresse und Zugangsdaten deines **Home-Assistant-MQTT-Brokers** ein.
2. **Bauen & Flashen:**
   - Öffne den Ordner `Landers` in VSCode mit installierter PlatformIO-Extension.
   - Unten in der PlatformIO-Statusleiste die Umgebung `lander-co2` wählen.
   - **Build** (Haken-Symbol) und anschließend **Upload** (Pfeil-Symbol) ausführen.
3. **Prüfen im Serial Monitor (`115200` Baud):**
   Beim Start läuft automatisch ein I2C-Scanner. Wenn die Verkabelung stimmt, erscheint:
   ```text
   [I2C] Found device at 0x62 (Sensirion SCD40/SCD41)
   [SCD4x] Initialized and periodic measurement started (~5s per sample).
   [SCD4x] Reading: CO2=642 ppm | Temp=22.4 C | RH=47.8 %
   ```

---

## Home Assistant Einbindung (MQTT Auto-Discovery)

Du musst in Home Assistant **keine YAML-Sensoren von Hand anlegen**:

1. Installiere in Home Assistant (falls noch nicht vorhanden) das Add-on **Mosquitto broker** und aktiviere die Integration **MQTT** (*Einstellungen → Geräte & Dienste → MQTT*).
2. Lege ggf. einen eigenen Home-Assistant-Benutzer (z. B. `mqtt_user`) an und trage ihn in `include/secrets.h` ein.
3. Sobald der ESP32 sich mit WLAN und MQTT verbindet, erscheint unter **Einstellungen → Geräte & Dienste → MQTT → Geräte** automatisch das Gerät **`Lander CO2`** mit folgenden Entitäten:
   - **CO2** (`ppm`, `carbon_dioxide`)
   - **Temperatur** (`°C`, `temperature`)
   - **Luftfeuchtigkeit** (`%`, `humidity`)
   - **WLAN Signal** (`dBm`, Diagnose)
   - Automatische Verfügbarkeit (`online` / `offline` über MQTT Last Will)

---

## Weitere Landers / Sensoren hinzufügen

1. Neue Sensorklasse unter `src/sensors/` erstellen, die von `SensorBase` erbt (`begin()`, `publishDiscovery()`, `loop()`).
2. Neues Profil in `include/config.h` anlegen (z. B. `LANDER_PROFILE_PLANT`) und in `src/main.cpp` registrieren.
3. Eine neue `[env:lander-...]`-Sektion in `platformio.ini` ergänzen, die von `lander_base` erbt.
