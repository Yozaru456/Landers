#include "RgbLed.h"

#if ENABLE_RGB_LED

void RgbLed::writeChannel(int pin, uint8_t brightness) const {
    if (pin < 0) {
        return;
    }
#if RGB_LED_COMMON_ANODE
    // Common Anode (+ at 3V3): active-LOW PWM (255 = off, 0 = full brightness)
    analogWrite(pin, static_cast<uint8_t>(255 - brightness));
#else
    analogWrite(pin, brightness);
#endif
}

void RgbLed::begin() {
    pinMode(RGB_LED_R_PIN, OUTPUT);
    pinMode(RGB_LED_G_PIN, OUTPUT);
    pinMode(RGB_LED_B_PIN, OUTPUT);
    off();

    // Short R -> G -> B startup self-test so wiring and polarity are immediately visible
    setColor(180, 0, 0);
    delay(250);
    setColor(0, 180, 0);
    delay(250);
    setColor(0, 0, 180);
    delay(250);

    level_ = Co2Level::kWaiting;
    applyLevelColor();

    Serial.printf("[RGB] Common-%s RGB LED ready (R=GPIO%d, G=GPIO%d, B=GPIO%d)\n",
                  RGB_LED_COMMON_ANODE ? "Anode" : "Cathode",
                  RGB_LED_R_PIN,
                  RGB_LED_G_PIN,
                  RGB_LED_B_PIN);
}

void RgbLed::setColor(uint8_t red, uint8_t green, uint8_t blue) {
    lastR_ = red;
    lastG_ = green;
    lastB_ = blue;

    if (!enabled_) {
        writeChannel(RGB_LED_R_PIN, 0);
        writeChannel(RGB_LED_G_PIN, 0);
        writeChannel(RGB_LED_B_PIN, 0);
        return;
    }

    writeChannel(RGB_LED_R_PIN, red);
    writeChannel(RGB_LED_G_PIN, green);
    writeChannel(RGB_LED_B_PIN, blue);
}

void RgbLed::off() {
    writeChannel(RGB_LED_R_PIN, 0);
    writeChannel(RGB_LED_G_PIN, 0);
    writeChannel(RGB_LED_B_PIN, 0);
}

void RgbLed::setEnabled(bool enabled) {
    if (enabled_ == enabled) {
        return;
    }
    enabled_ = enabled;
    if (enabled_) {
        setColor(lastR_, lastG_, lastB_);
    } else {
        off();
    }
}

void RgbLed::applyLevelColor() {
    switch (level_) {
        case Co2Level::kWaiting:
            // Soft blue while sensor warms up
            setColor(0, 20, 60);
            break;
        case Co2Level::kOk:
            // Calm green (< 1000 ppm)
            setColor(0, 90, 0);
            break;
        case Co2Level::kWarn:
            // Purple (1000..1300 ppm)
            setColor(160, 0, 220);
            break;
        case Co2Level::kAlarm:
            // Bright red (> 1300 ppm)
            setColor(255, 0, 0);
            break;
    }
}

void RgbLed::updateForCo2(bool hasReading, uint16_t co2Ppm) {
    if (!hasReading) {
        return;
    }

    Co2Level nextLevel = level_;

    if (level_ == Co2Level::kWaiting) {
        if (co2Ppm >= CO2_ALARM_HIGH_PPM) {
            nextLevel = Co2Level::kAlarm;
        } else if (co2Ppm >= CO2_WARN_HIGH_PPM) {
            nextLevel = Co2Level::kWarn;
        } else {
            nextLevel = Co2Level::kOk;
        }
    } else if (level_ == Co2Level::kOk) {
        if (co2Ppm >= CO2_ALARM_HIGH_PPM) {
            nextLevel = Co2Level::kAlarm;
        } else if (co2Ppm >= CO2_WARN_HIGH_PPM) {
            nextLevel = Co2Level::kWarn;
        }
    } else if (level_ == Co2Level::kWarn) {
        if (co2Ppm >= CO2_ALARM_HIGH_PPM) {
            nextLevel = Co2Level::kAlarm;
        } else if (co2Ppm <= CO2_WARN_LOW_PPM) {
            nextLevel = Co2Level::kOk;
        }
    } else if (level_ == Co2Level::kAlarm) {
        if (co2Ppm <= CO2_WARN_LOW_PPM) {
            nextLevel = Co2Level::kOk;
        } else if (co2Ppm <= CO2_ALARM_LOW_PPM) {
            nextLevel = Co2Level::kWarn;
        }
    }

    if (nextLevel != level_) {
        level_ = nextLevel;
        applyLevelColor();
        const char* label = (level_ == Co2Level::kAlarm)  ? "RED (ALARM)"
                            : (level_ == Co2Level::kWarn) ? "PURPLE (LUEFTEN)"
                                                          : "GREEN (OK)";
        Serial.printf("[RGB] CO2=%u ppm -> %s\n", co2Ppm, label);
    }
}

#endif
