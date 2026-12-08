#include <Arduino.h>
#include <Wire.h>

#include "NeoPixelStrip.h"
#include "OledDisplay.h"
#include "RgbLed.h"
#include "Scd4xSensor.h"
#include "config.h"

namespace {

Scd4xSensor scd4xSensor(Wire);

#if OLED_USE_SHARED_I2C
OledDisplay oledDisplay(Wire);
#else
OledDisplay oledDisplay(Wire1);
#endif

#if ENABLE_NEOPIXEL
NeoPixelStrip neoPixelStrip;
#elif ENABLE_RGB_LED
RgbLed rgbLed;
#elif CO2_ALERT_LED_PIN >= 0
bool co2AlertActive = false;
#endif

bool outputsEnabled = true;

#if TOUCH_PIN >= 0
bool touchPressed = false;
bool touchLongHandled = false;
unsigned long touchPressStartMs = 0;
unsigned long lastTouchSampleMs = 0;
constexpr unsigned long kTouchDebounceMs = 30;
#endif

void setOutputsEnabled(bool enabled) {
    outputsEnabled = enabled;
    oledDisplay.setEnabled(enabled);

#if ENABLE_NEOPIXEL
    neoPixelStrip.setEnabled(enabled);
#elif ENABLE_RGB_LED
    rgbLed.setEnabled(enabled);
#elif CO2_ALERT_LED_PIN >= 0
    digitalWrite(CO2_ALERT_LED_PIN, (enabled && co2AlertActive) ? HIGH : LOW);
#endif

    Serial.printf("[Mode] Night mode %s (OLED & LED %s)\n",
                  enabled ? "OFF" : "ON",
                  enabled ? "ON" : "OFF");
}

void setupIndicators() {
#if ENABLE_NEOPIXEL
    neoPixelStrip.begin();
#elif ENABLE_RGB_LED
    rgbLed.begin();
#elif CO2_ALERT_LED_PIN >= 0
    pinMode(CO2_ALERT_LED_PIN, OUTPUT);
    digitalWrite(CO2_ALERT_LED_PIN, LOW);

    for (int i = 0; i < 2; ++i) {
        digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        delay(200);
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        delay(200);
    }

    Serial.printf("[LED] CO2 alert LED ready on GPIO%d (ON >= %d ppm, OFF <= %d ppm)\n",
                  CO2_ALERT_LED_PIN,
                  CO2_WARN_HIGH_PPM,
                  CO2_WARN_LOW_PPM);
#endif
}

void updateIndicators() {
#if ENABLE_NEOPIXEL
    neoPixelStrip.updateForCo2(scd4xSensor.hasValidReading(), scd4xSensor.co2Ppm());
#elif ENABLE_RGB_LED
    rgbLed.updateForCo2(scd4xSensor.hasValidReading(), scd4xSensor.co2Ppm());
#elif CO2_ALERT_LED_PIN >= 0
    if (!scd4xSensor.hasValidReading()) {
        return;
    }

    const uint16_t co2 = scd4xSensor.co2Ppm();
    if (!co2AlertActive && co2 >= CO2_WARN_HIGH_PPM) {
        co2AlertActive = true;
        if (outputsEnabled) {
            digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        }
        Serial.printf("[LED] CO2 HIGH (%u ppm >= %d ppm) -> LED ON\n",
                      co2,
                      CO2_WARN_HIGH_PPM);
    } else if (co2AlertActive && co2 <= CO2_WARN_LOW_PPM) {
        co2AlertActive = false;
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        Serial.printf("[LED] CO2 OK (%u ppm <= %d ppm) -> LED OFF\n",
                      co2,
                      CO2_WARN_LOW_PPM);
    }
#endif
}

void setupTouchSensor() {
#if TOUCH_PIN >= 0
    pinMode(TOUCH_PIN, TOUCH_ACTIVE_HIGH ? INPUT_PULLDOWN : INPUT_PULLUP);
    Serial.printf("[Touch] Ready on GPIO%d (active-%s): short tap = next page, hold %.1fs = night mode\n",
                  TOUCH_PIN,
                  TOUCH_ACTIVE_HIGH ? "HIGH" : "LOW",
                  TOUCH_LONG_PRESS_MS / 1000.0f);
#endif
}

void handleTouchSensor() {
#if TOUCH_PIN >= 0
    const unsigned long now = millis();
    if (now - lastTouchSampleMs < kTouchDebounceMs) {
        return;
    }
    lastTouchSampleMs = now;

    const int raw = digitalRead(TOUCH_PIN);
    const bool isPressed = TOUCH_ACTIVE_HIGH ? (raw == HIGH) : (raw == LOW);

    if (isPressed && !touchPressed) {
        touchPressed = true;
        touchLongHandled = false;
        touchPressStartMs = now;
        return;
    }

    if (isPressed && touchPressed && !touchLongHandled) {
        if (now - touchPressStartMs >= TOUCH_LONG_PRESS_MS) {
            touchLongHandled = true;
            Serial.println("[Touch] Long press detected -> toggling night mode.");
            setOutputsEnabled(!outputsEnabled);
        }
        return;
    }

    if (!isPressed && touchPressed) {
        touchPressed = false;
        if (!touchLongHandled) {
            if (!outputsEnabled) {
                Serial.println("[Touch] Short tap -> waking display & LED.");
                setOutputsEnabled(true);
            } else {
                Serial.println("[Touch] Short tap -> next OLED page.");
                oledDisplay.nextPage();
            }
        }
    }
#endif
}

void scanI2cBus() {
    Serial.printf("[I2C] Scanning Wire (SDA=GPIO%d, SCL=GPIO%d)...\n",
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
            } else if (addr == 0x3C || addr == 0x3D) {
                Serial.print(" (SSD1306 OLED)");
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
    const unsigned long serialWaitStart = millis();
    while (!Serial && (millis() - serialWaitStart < 2500)) {
        delay(10);
    }
    delay(200);

    Serial.println();
    Serial.println("========================================");
    Serial.printf(" Landers Offline v%s (%s)\n", LANDER_FW_VERSION, ESP.getChipModel());
    Serial.println(" Mode: Standalone (no WiFi / no HA)");
    Serial.println("========================================");

    setupIndicators();
    setupTouchSensor();

    // SCD4x needs up to ~1000 ms after power-on before responding on I2C
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_CLOCK_HZ);
    Wire.setTimeOut(50);
#if !OLED_USE_SHARED_I2C
    Wire1.begin(OLED_SDA_PIN, OLED_SCL_PIN, 100000);
    Wire1.setTimeOut(50);
#endif

    scanI2cBus();

    if (oledDisplay.begin()) {
        oledDisplay.showStartup("LANDERS", "Offline CO2 Monitor");
    }

    scd4xSensor.begin();
}

void loop() {
    handleTouchSensor();
    scd4xSensor.loop();
    updateIndicators();
    oledDisplay.update(scd4xSensor.hasValidReading(),
                       scd4xSensor.co2Ppm(),
                       scd4xSensor.temperatureC(),
                       scd4xSensor.humidityPct());
}
