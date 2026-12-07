#pragma once

#include <Arduino.h>
#include <SensirionI2cScd4x.h>
#include <Wire.h>
#include "config.h"

class Scd4xSensor {
public:
    explicit Scd4xSensor(TwoWire& wire);

    bool begin();
    void loop();

    bool isInitialized() const { return initialized_; }
    bool hasValidReading() const { return hasValidReading_; }
    uint16_t co2Ppm() const { return co2Ppm_; }
    float temperatureC() const { return temperatureC_; }
    float humidityPct() const { return humidityPct_; }

private:
    TwoWire& wire_;
    SensirionI2cScd4x sensor_;
    bool initialized_ = false;
    bool serialLogged_ = false;
    bool hasValidReading_ = false;

    uint16_t co2Ppm_ = 0;
    float temperatureC_ = 0.0f;
    float humidityPct_ = 0.0f;

    unsigned long lastInitAttemptMs_ = 0;
    unsigned long lastPollMs_ = 0;
    unsigned long lastReadingMs_ = 0;
    uint8_t consecutiveErrors_ = 0;

    static constexpr unsigned long kInitRetryIntervalMs = 10000;
    static constexpr unsigned long kPollIntervalMs = 2500;
#if SCD4X_LOW_POWER_MODE
    static constexpr unsigned long kReadingTimeoutMs = 65000;
#else
    static constexpr unsigned long kReadingTimeoutMs = 20000;
#endif
    static constexpr uint8_t kMaxConsecutiveErrors = 3;

    void logError(const char* action, int16_t error) const;
};
