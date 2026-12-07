#pragma once

#include <Arduino.h>
#include "config.h"

#if ENABLE_RGB_LED

class RgbLed {
public:
    enum class Co2Level : uint8_t {
        kWaiting = 0,
        kOk,
        kWarn,
        kAlarm,
    };

    void begin();
    void setColor(uint8_t red, uint8_t green, uint8_t blue);
    void off();

    void setEnabled(bool enabled);
    bool isEnabled() const { return enabled_; }

    void updateForCo2(bool hasReading, uint16_t co2Ppm);

private:
    bool enabled_ = true;
    Co2Level level_ = Co2Level::kWaiting;
    uint8_t lastR_ = 0;
    uint8_t lastG_ = 0;
    uint8_t lastB_ = 0;

    void writeChannel(int pin, uint8_t brightness) const;
    void applyLevelColor();
};

#endif
