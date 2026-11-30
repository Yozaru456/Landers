#include "core/WifiManager.h"

#include <WiFi.h>
#include "config.h"

void WifiManager::begin(const char* ssid, const char* password, const char* hostname) {
    ssid_ = ssid;
    password_ = password;
    hostname_ = hostname;

    WiFi.mode(WIFI_STA);
    WiFi.setHostname(hostname_);
    WiFi.setAutoReconnect(true);

    startConnection();
}

void WifiManager::startConnection() {
    if (ssid_ == nullptr || strlen(ssid_) == 0) {
        return;
    }

    Serial.printf("[WiFi] Connecting to '%s'...\n", ssid_);
    WiFi.begin(ssid_, password_);
    lastReconnectAttemptMs_ = millis();
}

void WifiManager::loop() {
    const bool connected = isConnected();

    if (connected && !wasConnected_) {
        wasConnected_ = true;
        Serial.printf("[WiFi] Connected! IP: %s | RSSI: %d dBm\n",
                      WiFi.localIP().toString().c_str(),
                      WiFi.RSSI());
        return;
    }

    if (!connected && wasConnected_) {
        wasConnected_ = false;
        Serial.println("[WiFi] Connection lost.");
    }

    if (!connected && (millis() - lastReconnectAttemptMs_ >= WIFI_RECONNECT_INTERVAL_MS)) {
        WiFi.disconnect();
        startConnection();
    }
}

bool WifiManager::isConnected() const {
    return WiFi.status() == WL_CONNECTED;
}

int32_t WifiManager::getRssi() const {
    return isConnected() ? WiFi.RSSI() : 0;
}
