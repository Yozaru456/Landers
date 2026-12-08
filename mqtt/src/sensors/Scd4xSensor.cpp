#include "sensors/Scd4xSensor.h"

#if ENABLE_SENSOR_SCD4X

#include <ArduinoJson.h>
#include <Wire.h>
#include <math.h>

namespace {
constexpr int16_t kScdNoError = 0;
}

void Scd4xSensor::logError(const char* action, int16_t error) const {
    char errorMessage[64];
    errorToString(error, errorMessage, sizeof(errorMessage));
    Serial.printf("[SCD4x] %s failed (%d): %s\n", action, error, errorMessage);
}

bool Scd4xSensor::begin() {
    lastInitAttemptMs_ = millis();

    // Both SCD40 and SCD41 share I2C address 0x62 (SCD41_I2C_ADDR_62)
    sensor_.begin(Wire, SCD41_I2C_ADDR_62);
    delay(30);

    // Ensure the sensor is awake, stopped, and cleanly reinitialized from EEPROM
    sensor_.wakeUp();
    delay(30);

    int16_t error = sensor_.stopPeriodicMeasurement();
    if (error != kScdNoError) {
        logError("stopPeriodicMeasurement", error);
        initialized_ = false;
        return false;
    }
    delay(500);

    error = sensor_.reinit();
    if (error != kScdNoError) {
        logError("reinit", error);
        initialized_ = false;
        return false;
    }
    delay(50);

    if (!selfTestDone_) {
        selfTestDone_ = true;

        uint64_t serialNumber = 0;
        error = sensor_.getSerialNumber(serialNumber);
        if (error == kScdNoError) {
            Serial.printf("[SCD4x] Serial number: 0x%012llX\n",
                          static_cast<unsigned long long>(serialNumber));
        } else {
            logError("getSerialNumber", error);
        }
    }

#if SCD4X_LOW_POWER_MODE
    error = sensor_.startLowPowerPeriodicMeasurement();
    const char* startAction = "startLowPowerPeriodicMeasurement";
    const char* modeLabel = "low-power (~30s per sample)";
#else
    error = sensor_.startPeriodicMeasurement();
    const char* startAction = "startPeriodicMeasurement";
    const char* modeLabel = "standard (~5s per sample)";
#endif
    if (error != kScdNoError) {
        logError(startAction, error);
        initialized_ = false;
        return false;
    }

    initialized_ = true;
    lastReadingMs_ = millis();
    consecutiveErrors_ = 0;
    Serial.printf("[SCD4x] Initialized and periodic measurement started (%s).\n", modeLabel);
    return true;
}

void Scd4xSensor::publishDiscovery(HaMqttClient& mqtt) {
    const String stateTopic = mqtt.buildTopic("scd4x/state");

    HaSensorConfig co2Cfg;
    co2Cfg.objectId = "co2";
    co2Cfg.name = "CO2";
    co2Cfg.stateTopic = stateTopic.c_str();
    co2Cfg.valueTemplate = "{{ value_json.co2 }}";
    co2Cfg.deviceClass = "carbon_dioxide";
    co2Cfg.stateClass = "measurement";
    co2Cfg.unit = "ppm";
    co2Cfg.displayPrecision = 0;
    mqtt.publishSensorDiscovery(co2Cfg);

    HaSensorConfig tempCfg;
    tempCfg.objectId = "temperature";
    tempCfg.name = "Temperatur";
    tempCfg.stateTopic = stateTopic.c_str();
    tempCfg.valueTemplate = "{{ value_json.temperature }}";
    tempCfg.deviceClass = "temperature";
    tempCfg.stateClass = "measurement";
    tempCfg.unit = "°C";
    tempCfg.displayPrecision = 1;
    mqtt.publishSensorDiscovery(tempCfg);

    HaSensorConfig humCfg;
    humCfg.objectId = "humidity";
    humCfg.name = "Luftfeuchtigkeit";
    humCfg.stateTopic = stateTopic.c_str();
    humCfg.valueTemplate = "{{ value_json.humidity }}";
    humCfg.deviceClass = "humidity";
    humCfg.stateClass = "measurement";
    humCfg.unit = "%";
    humCfg.displayPrecision = 1;
    mqtt.publishSensorDiscovery(humCfg);

    Serial.println("[SCD4x] Home Assistant discovery configs published.");
}

void Scd4xSensor::publishReading(HaMqttClient& mqtt) {
    JsonDocument doc;
    doc["co2"] = co2Ppm_;
    doc["temperature"] = round(static_cast<double>(temperatureC_) * 10.0) / 10.0;
    doc["humidity"] = round(static_cast<double>(humidityPct_) * 10.0) / 10.0;

    String payload;
    serializeJson(doc, payload);

    const String stateTopic = mqtt.buildTopic("scd4x/state");
    if (mqtt.publishState(stateTopic.c_str(), payload.c_str(), false)) {
        lastPublishMs_ = millis();
        publishedOnce_ = true;
        Serial.printf("[SCD4x] Published -> %s: %s\n", stateTopic.c_str(), payload.c_str());
    }
}

void Scd4xSensor::loop(HaMqttClient& mqtt) {
    const unsigned long now = millis();

    if (!initialized_) {
        if (now - lastInitAttemptMs_ >= kInitRetryIntervalMs) {
            Serial.println("[SCD4x] Retrying sensor initialization...");
            begin();
        }
        return;
    }

    if (now - lastPollMs_ >= kPollIntervalMs) {
        lastPollMs_ = now;

        uint16_t rawStatus = 0;
        int16_t error = sensor_.getDataReadyStatusRaw(rawStatus);
        if (error != kScdNoError) {
            logError("getDataReadyStatusRaw", error);
            if (++consecutiveErrors_ >= kMaxConsecutiveErrors) {
                Serial.println("[SCD4x] Too many I2C errors - scheduling sensor re-init.");
                initialized_ = false;
            }
            return;
        }

        const bool dataReady = (rawStatus & 0x07FF) != 0;
        if (dataReady) {
            uint16_t co2 = 0;
            float temp = 0.0f;
            float hum = 0.0f;

            error = sensor_.readMeasurement(co2, temp, hum);
            if (error != kScdNoError) {
                logError("readMeasurement", error);
                if (++consecutiveErrors_ >= kMaxConsecutiveErrors) {
                    Serial.println("[SCD4x] Too many read errors - scheduling sensor re-init.");
                    initialized_ = false;
                }
                return;
            }

            consecutiveErrors_ = 0;
            lastReadingMs_ = now;

            if (co2 == 0) {
                Serial.println("[SCD4x] Skipping invalid sample (CO2 == 0).");
                return;
            }

            co2Ppm_ = co2;
            temperatureC_ = temp;
            humidityPct_ = hum;
            hasValidReading_ = true;

            Serial.printf("[SCD4x] Reading: CO2=%u ppm | Temp=%.1f C | RH=%.1f %%\n",
                          co2Ppm_,
                          temperatureC_,
                          humidityPct_);
        } else {
            if (rawStatus == 0x0000) {
                Serial.println("[SCD4x] Sensor in IDLE (0x0000) - possible brownout.");
            }
            if (now - lastReadingMs_ >= kReadingTimeoutMs) {
                // SCD4x falls back to idle mode after a brief power dip / brownout
                Serial.printf("[SCD4x] No new reading for %lus - reinitializing...\n",
                              kReadingTimeoutMs / 1000UL);
                begin();
                return;
            }
        }
    }

    if (hasValidReading_ && mqtt.isConnected()) {
        if (!publishedOnce_ || (now - lastPublishMs_ >= PUBLISH_INTERVAL_MS)) {
            publishReading(mqtt);
        }
    }
}

#endif
