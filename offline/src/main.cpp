#include <Arduino.h>
#include <Wire.h>

#include "OledDisplay.h"
#include "Scd4xSensor.h"
#include "config.h"

namespace {

Scd4xSensor scd4xSensor(Wire);
OledDisplay oledDisplay(Wire1);
bool co2AlertActive = false;

void setupAlertLed() {
#if CO2_ALERT_LED_PIN >= 0
    pinMode(CO2_ALERT_LED_PIN, OUTPUT);
    digitalWrite(CO2_ALERT_LED_PIN, LOW);

    // Short startup blink test to verify LED wiring
    for (int i = 0; i < 2; ++i) {
        digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        delay(200);
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        delay(200);
    }

    Serial.printf("[LED] CO2 alert LED ready on GPIO%d (ON >= %d ppm, OFF <= %d ppm)\n",
                  CO2_ALERT_LED_PIN,
                  CO2_ALERT_HIGH_PPM,
                  CO2_ALERT_LOW_PPM);
#endif
}

void updateCo2AlertLed() {
#if CO2_ALERT_LED_PIN >= 0
    if (!scd4xSensor.hasValidReading()) {
        return;
    }

    const uint16_t co2 = scd4xSensor.co2Ppm();
    if (!co2AlertActive && co2 >= CO2_ALERT_HIGH_PPM) {
        co2AlertActive = true;
        digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        Serial.printf("[LED] CO2 HIGH (%u ppm >= %d ppm) -> LED ON\n",
                      co2,
                      CO2_ALERT_HIGH_PPM);
    } else if (co2AlertActive && co2 <= CO2_ALERT_LOW_PPM) {
        co2AlertActive = false;
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        Serial.printf("[LED] CO2 OK (%u ppm <= %d ppm) -> LED OFF\n",
                      co2,
                      CO2_ALERT_LOW_PPM);
    }
#endif
}

void scanI2cBus() {
    Serial.printf("[I2C] Scanning sensor bus (SDA=GPIO%d, SCL=GPIO%d)...\n",
                  I2C_SDA_PIN,
                  I2C_SCL_PIN);

    uint8_t foundCount = 0;
    for (uint8_t addr = 1; addr < 127; ++addr) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            ++foundCount;
            Serial.printf("[I2C] Found device at 0x%02X", addr);
            if (addr == 0x62) {
                Serial.print(" (Sensirion SCD40/SCD41)");
            }
            Serial.println();
        }
    }

    if (foundCount == 0) {
        Serial.println("[I2C] WARNING: No I2C devices found! Check wiring (SDA/SCL/3V3/GND).");
    }
}

}  // namespace

void setup() {
    // Keep Bluetooth powered off to save energy and minimize self-heating
    btStop();

    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("========================================");
    Serial.printf(" Landers Offline v%s (%s)\n", LANDER_FW_VERSION, ESP.getChipModel());
    Serial.println(" Mode: Standalone (no WiFi / no HA)");
    Serial.println("========================================");

    setupAlertLed();

    Wire1.begin(OLED_SDA_PIN, OLED_SCL_PIN, 100000);
    if (oledDisplay.begin()) {
        oledDisplay.showStartup("LANDERS", "Offline CO2 Monitor");
    }

    // SCD4x needs up to ~1000 ms after power-on before responding on I2C
    delay(300);
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_CLOCK_HZ);
    scanI2cBus();
    scd4xSensor.begin();
}

void loop() {
    scd4xSensor.loop();
    updateCo2AlertLed();
    oledDisplay.update(scd4xSensor.hasValidReading(),
                       scd4xSensor.co2Ppm(),
                       scd4xSensor.temperatureC(),
                       scd4xSensor.humidityPct());
}
