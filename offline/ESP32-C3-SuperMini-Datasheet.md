# ESP32-C3 SuperMini – Dev-Board Datenblatt & Referenz

> Hinweis: Da der **ESP32-C3 SuperMini** ein offenes Drittanbieter-Design (Nologo/AliExpress) ist, existiert kein einzelnes Hersteller-PDF fürs Dev-Board. Diese Seite fasst alle verifizierten Board-Daten aus dem Originalschaltplan ([esp32-c3-supermini-schematic.png](esp32-c3-supermini-schematic.png)) und dem offiziellen Espressif-Chip-Datenblatt ([esp32-c3_datasheet_en.pdf](esp32-c3_datasheet_en.pdf)) zusammen.

---

## Pinout

![ESP32-C3 SuperMini Pinout](esp32-c3-supermini-pinout.jpg)

---

## Technische Daten (Board & Onboard-Bauteile)

| Eigenschaft | Wert |
| --- | --- |
| **Mikrocontroller (SoC)** | Espressif `ESP32-C3FN4` (32-Bit RISC-V Single-Core, bis `160 MHz`) |
| **Speicher** | `400 KB` SRAM, `384 KB` ROM, `4 MB` interner SPI-Flash |
| **Funk** | 2,4 GHz Wi-Fi (`802.11 b/g/n`), Bluetooth 5.0 LE, Keramik-Antenne |
| **USB-Anschluss** | USB-C (natives USB-Serial/JTAG über `GPIO 18` / `GPIO 19`, kein externer UART-Chip) |
| **3,3 V Onboard-LDO** | `ME6211C33` (SOT-23-5, ca. `300–500 mA` max., für größere Lasten externen LDO an `5V` nutzen!) |
| **Eingangsschutzdiode** | `BAT60J` (Schottky zwischen `VBUS` und `VSYS` → **`5V`-Pin `H2 Pin 8` liegt direkt an `VBUS` vor der Diode!**) |
| **Logikpegel** | `3,3 V` (Pins sind **nicht** 5 V-tolerant!) |
| **Onboard-LEDs** | Rote `PWR`-LED an `VSYS`; Blaue User-LED an **`GPIO 8`** (**active-LOW**: `LOW` = AN) |
| **Taster** | `BOOT` an **`GPIO 9`** (10 kΩ Pull-up), `RST` an `CHIP_EN` |
| **Schnittstellen** | 1× I2C, 1× SPI, 2× UART, 4× 12-Bit ADC (`GPIO 0–4`), PWM auf allen GPIOs |
| **Abmessungen** | **`22,52 mm × 18,00 mm`**, Reihenabstand **`15,24 mm`** (2,54 mm Raster, 2× 8 Pins) |

---

## Vollständige Pinbelegung (16 Pins)

### Linke Seite (USB-C oben, von oben nach unten)
| Board-Aufdruck | GPIO | Funktionen / Besonderheiten |
| --- | --- | --- |
| `5` | `GPIO 5` | ADC2_CH0, MISO, PWM – frei nutzbar |
| `6` | `GPIO 6` | MOSI, PWM – frei nutzbar |
| `7` | `GPIO 7` | SS, PWM – frei nutzbar |
| `8` | `GPIO 8` | **Strapping-Pin** + **blaue Onboard-LED (active-LOW)** |
| `9` | `GPIO 9` | **Strapping-Pin** + **`BOOT`-Taster** (`LOW` beim Boot = Flash-Modus) |
| `10` | `GPIO 10` | PWM – frei nutzbar |
| `20` | `GPIO 20` | `U0RXD` (frei nutzbar, solange USB nativ über `GPIO 18/19` läuft) |
| `21` | `GPIO 21` | `U0TXD` (frei nutzbar, solange USB nativ über `GPIO 18/19` läuft) |

### Rechte Seite (USB-C oben, von oben nach unten)
| Board-Aufdruck | GPIO / Signal | Funktionen / Besonderheiten |
| --- | --- | --- |
| `5V` | `VBUS` | **Direkt mit USB-C `VBUS` (~5,0 V) verbunden** (vor der `BAT60J`-Diode) |
| `G` | `GND` | Masse |
| `3.3` | `3V3` | Ausgang des Onboard-Reglers `ME6211C33` (max. ~300–500 mA inkl. ESP32) |
| `4` | `GPIO 4` | ADC1_CH4, SCK, PWM – frei nutzbar |
| `3` | `GPIO 3` | ADC1_CH3, PWM – frei nutzbar |
| `2` | `GPIO 2` | ADC1_CH2, **Strapping-Pin** (beim Boot nicht nach `GND` ziehen) |
| `1` | `GPIO 1` | ADC1_CH1, PWM – frei nutzbar |
| `0` | `GPIO 0` | ADC1_CH0, PWM – frei nutzbar |

---

## Abmessungen

![ESP32-C3 SuperMini Abmessungen](esp32-c3-supermini-dimensions.png)

---

## Schaltplan (Schematic)

![ESP32-C3 SuperMini Schaltplan](esp32-c3-supermini-schematic.png)

---

## Weitere Referenzen im Ordner
- [esp32-c3_datasheet_en.pdf](esp32-c3_datasheet_en.pdf) – Offizielles Espressif ESP32-C3 Chip-Datenblatt
- [WS2812B_datasheet.pdf](WS2812B_datasheet.pdf) – Worldsemi WS2812B LED-Datenblatt
- [lm1117-circuit.png](lm1117-circuit.png) – LM1117 Beschaltungsbeispiel
