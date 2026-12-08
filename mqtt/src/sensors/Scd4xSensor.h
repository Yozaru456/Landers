#pragma once

#include "config.h"

#if ENABLE_SENSOR_SCD4X

#include <Arduino.h>
#include <SensirionI2cScd4x.h>
#include "core/SensorBase.h"

class Scd4xSensor : public SensorBase {
public:
    const char* name() const override { return "SCD4x"; }
    bool begin() override;
    void publishDiscovery(HaMqttClient& mqtt) override;
    void loop(HaMqttClient& mqtt) override;

    bool isInitialized() const { return initialized_; }
    bool hasValidReading() const { return hasValidReading_; }
    uint16_t co2Ppm() const { return co2Ppm_; }
    float temperatureC() const { return temperatureC_; }
    float humidityPct() const { return humidityPct_; }

private:
    SensirionI2cScd4x sensor_;
    bool initialized_ = false;
    bool selfTestDone_ = false;
    bool hasValidReading_ = false;
    bool publishedOnce_ = false;

    uint16_t co2Ppm_ = 0;
    float temperatureC_ = 0.0f;
    float humidityPct_ = 0.0f;

    unsigned long lastInitAttemptMs_ = 0;
    unsigned long lastPollMs_ = 0;
    unsigned long lastReadingMs_ = 0;
    unsigned long lastPublishMs_ = 0;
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
    void publishReading(HaMqttClient& mqtt);
};

#endif
