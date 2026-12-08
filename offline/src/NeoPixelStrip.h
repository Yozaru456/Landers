#pragma once

#include <Arduino.h>
#include "config.h"

#if ENABLE_NEOPIXEL

#include <Adafruit_NeoPixel.h>

class NeoPixelStrip {
public:
    enum class Co2Level : uint8_t {
        kWaiting = 0,
        kOk,
        kWarn,
        kAlarm,
    };

    NeoPixelStrip();

    void begin();
    void setEnabled(bool enabled);
    bool isEnabled() const { return enabled_; }

    void updateForCo2(bool hasReading, uint16_t co2Ppm);

private:
    Adafruit_NeoPixel strip_;
    bool enabled_ = true;
    Co2Level level_ = Co2Level::kWaiting;

    void showStage(uint8_t activeCount, uint8_t red, uint8_t green, uint8_t blue);
    void applyLevel();
};

#endif
