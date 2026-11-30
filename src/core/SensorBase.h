#pragma once

#include "core/HaMqttClient.h"

// Common interface for all pluggable Lander sensor modules.
class SensorBase {
public:
    virtual ~SensorBase() = default;

    virtual const char* name() const = 0;
    virtual bool begin() = 0;
    virtual void publishDiscovery(HaMqttClient& mqtt) = 0;
    virtual void loop(HaMqttClient& mqtt) = 0;
};
