# Landers – Home Assistant (ESPHome + OTA)

ESPHome-Konfiguration für den **Lander CO2** auf Basis eines **ESP32 DevKit V1** mit kabellosen OTA-Updates direkt aus dem Home-Assistant ESPHome-Dashboard.

## Enthaltene Hardware
- **SCD40 / SCD41** auf I2C-Bus 0 (`GPIO 21` SDA, `GPIO 22` SCL, Adresse `0x62`)
- **0,96" SSD1306 OLED** auf I2C-Bus 1 (`GPIO 18` SDA, `GPIO 19` SCL, Adresse `0x3C`) – wechselt alle 4 s durch CO2, Temperatur und Luftfeuchtigkeit
- **CO2-Warn-LED** an `GPIO 16` (`D16`, schaltet automatisch bei ≥ 1000 ppm ein und ≤ 950 ppm aus)

## Einrichtung
1. Kopiere `secrets.example.yaml` nach `secrets.yaml` (wird von Git ignoriert) und trage WLAN, API-Key und OTA-Passwort ein – oder übernimm `lander-co2.yaml` direkt in deinen Home-Assistant-Ordner `esphome/`.
2. Erstmalig per USB flashen (z. B. über `esphome run lander-co2.yaml` oder https://web.esphome.io), danach sind alle Updates kabellos per **OTA** möglich.
