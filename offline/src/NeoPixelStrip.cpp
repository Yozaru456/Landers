#include "NeoPixelStrip.h"

#if ENABLE_NEOPIXEL

namespace {
#if NEOPIXEL_ORDER_RGB
constexpr neoPixelType kPixelType = NEO_RGB + NEO_KHZ800;
#else
constexpr neoPixelType kPixelType = NEO_GRB + NEO_KHZ800;
#endif
}  // namespace

NeoPixelStrip::NeoPixelStrip()
    : strip_(NEOPIXEL_COUNT, NEOPIXEL_PIN, kPixelType) {}

void NeoPixelStrip::showStage(uint8_t activeCount, uint8_t red, uint8_t green, uint8_t blue) {
    strip_.clear();
    const uint32_t color = strip_.Color(red, green, blue);
    const uint8_t count = activeCount > NEOPIXEL_COUNT ? NEOPIXEL_COUNT : activeCount;
    for (uint8_t i = 0; i < count; ++i) {
        strip_.setPixelColor(i, color);
    }
    strip_.show();
}

void NeoPixelStrip::begin() {
    strip_.begin();
    strip_.setBrightness(NEOPIXEL_BRIGHTNESS);
    strip_.clear();
    strip_.show();

    // Short 3-stage startup self-test: 1x Green -> 2x Purple -> 3x Red
    showStage(1, 0, 220, 0);
    delay(220);
    showStage(2, 170, 0, 255);
    delay(220);
    showStage(3, 255, 0, 0);
    delay(260);

    level_ = Co2Level::kWaiting;
    applyLevel();

    Serial.printf("[NeoPixel] Ready: %dx WS2812B on GPIO%d (brightness=%d, order=%s)\n",
                  NEOPIXEL_COUNT,
                  NEOPIXEL_PIN,
                  NEOPIXEL_BRIGHTNESS,
                  NEOPIXEL_ORDER_RGB ? "RGB" : "GRB");
}

void NeoPixelStrip::setEnabled(bool enabled) {
    if (enabled_ == enabled) {
        return;
    }
    enabled_ = enabled;
    applyLevel();
}

void NeoPixelStrip::applyLevel() {
    if (!enabled_) {
        strip_.clear();
        strip_.show();
        return;
    }

    switch (level_) {
        case Co2Level::kWaiting:
            // 1 LED soft blue while sensor warms up
            showStage(1, 0, 40, 140);
            break;
        case Co2Level::kOk:
            // Stage 1 (< 1000 ppm): 1 LED green
            showStage(1, 0, 220, 0);
            break;
        case Co2Level::kWarn:
            // Stage 2 (1000..1300 ppm): 2 LEDs purple
            showStage(2, 170, 0, 255);
            break;
        case Co2Level::kAlarm:
            // Stage 3 (> 1300 ppm): all 3 LEDs red
            showStage(3, 255, 0, 0);
            break;
    }
}

void NeoPixelStrip::updateForCo2(bool hasReading, uint16_t co2Ppm) {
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
        applyLevel();
        const char* label = (level_ == Co2Level::kAlarm)  ? "3 LEDs RED (ALARM)"
                            : (level_ == Co2Level::kWarn) ? "2 LEDs PURPLE (LUEFTEN)"
                                                          : "1 LED GREEN (OK)";
        Serial.printf("[NeoPixel] CO2=%u ppm -> %s\n", co2Ppm, label);
    }
}

#endif
