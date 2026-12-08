#pragma once

#include <Arduino.h>

class WifiManager {
public:
    void begin(const char* ssid, const char* password, const char* hostname);
    void loop();

    bool isConnected() const;
    int32_t getRssi() const;

private:
    const char* ssid_ = nullptr;
    const char* password_ = nullptr;
    const char* hostname_ = nullptr;
    bool wasConnected_ = false;
    unsigned long lastReconnectAttemptMs_ = 0;

    void startConnection();
};
