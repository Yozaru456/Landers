#pragma once

#include <Arduino.h>
#include <PubSubClient.h>
#include <WiFi.h>
#include <functional>

struct HaSensorConfig {
    const char* objectId;
    const char* name;
    const char* stateTopic;
    const char* valueTemplate;
    const char* deviceClass = nullptr;
    const char* stateClass = nullptr;
    const char* unit = nullptr;
    const char* entityCategory = nullptr;
    int8_t displayPrecision = -1;
};

class HaMqttClient {
public:
    using ConnectedCallback = std::function<void(HaMqttClient&)>;

    void begin(const char* host,
               uint16_t port,
               const char* user,
               const char* password,
               const char* deviceId,
               const char* deviceName,
               const char* deviceModel,
               const char* fwVersion);

    void setOnConnected(ConnectedCallback callback);
    void loop(bool wifiConnected);

    bool isConnected();
    String buildTopic(const char* suffix) const;
    const String& availabilityTopic() const { return availabilityTopic_; }

    bool publishSensorDiscovery(const HaSensorConfig& cfg);
    bool publishState(const char* topic, const char* payload, bool retained = false);

private:
    WiFiClient wifiClient_;
    PubSubClient mqtt_{wifiClient_};
    bool enabled_ = false;

    const char* host_ = nullptr;
    uint16_t port_ = 1883;
    const char* user_ = nullptr;
    const char* password_ = nullptr;

    String deviceId_;
    String deviceName_;
    String deviceModel_;
    String fwVersion_;
    String availabilityTopic_;
    String haStatusTopic_;

    ConnectedCallback onConnected_;
    unsigned long lastReconnectAttemptMs_ = 0;

    void tryConnect();
    void handleMessage(char* topic, uint8_t* payload, unsigned int length);
};
