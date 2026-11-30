#include "core/HaMqttClient.h"

#include <ArduinoJson.h>
#include "config.h"

void HaMqttClient::begin(const char* host,
                         uint16_t port,
                         const char* user,
                         const char* password,
                         const char* deviceId,
                         const char* deviceName,
                         const char* deviceModel,
                         const char* fwVersion) {
    host_ = host;
    port_ = port;
    user_ = user;
    password_ = password;

    deviceId_ = deviceId;
    deviceName_ = deviceName;
    deviceModel_ = deviceModel;
    fwVersion_ = fwVersion;

    availabilityTopic_ = buildTopic("status");
    haStatusTopic_ = String(HA_DISCOVERY_PREFIX) + "/status";

    mqtt_.setServer(host_, port_);
    // HA discovery JSON payloads exceed PubSubClient's 256-byte default buffer
    mqtt_.setBufferSize(1024);
    mqtt_.setKeepAlive(30);
    mqtt_.setCallback([this](char* topic, uint8_t* payload, unsigned int length) {
        handleMessage(topic, payload, length);
    });
    enabled_ = true;
}

void HaMqttClient::setOnConnected(ConnectedCallback callback) {
    onConnected_ = std::move(callback);
}

void HaMqttClient::loop(bool wifiConnected) {
    if (!enabled_ || !wifiConnected) {
        return;
    }

    if (!mqtt_.connected()) {
        const unsigned long now = millis();
        if (lastReconnectAttemptMs_ == 0 ||
            (now - lastReconnectAttemptMs_ >= MQTT_RECONNECT_INTERVAL_MS)) {
            lastReconnectAttemptMs_ = now;
            tryConnect();
        }
        return;
    }

    mqtt_.loop();
}

bool HaMqttClient::isConnected() {
    return enabled_ && mqtt_.connected();
}

String HaMqttClient::buildTopic(const char* suffix) const {
    return String("landers/") + deviceId_ + "/" + suffix;
}

void HaMqttClient::tryConnect() {
    if (host_ == nullptr || strlen(host_) == 0) {
        return;
    }

    Serial.printf("[MQTT] Connecting to %s:%u as '%s'...\n",
                  host_,
                  port_,
                  deviceId_.c_str());

    const bool hasAuth = (user_ != nullptr && strlen(user_) > 0);
    const bool connected = hasAuth
        ? mqtt_.connect(deviceId_.c_str(),
                        user_,
                        password_ != nullptr ? password_ : "",
                        availabilityTopic_.c_str(),
                        0,
                        true,
                        "offline")
        : mqtt_.connect(deviceId_.c_str(),
                        availabilityTopic_.c_str(),
                        0,
                        true,
                        "offline");

    if (!connected) {
        Serial.printf("[MQTT] Connect failed (rc=%d). Retrying...\n", mqtt_.state());
        return;
    }

    Serial.println("[MQTT] Connected!");
    mqtt_.publish(availabilityTopic_.c_str(), "online", true);
    mqtt_.subscribe(haStatusTopic_.c_str());

    if (onConnected_) {
        onConnected_(*this);
    }
}

void HaMqttClient::handleMessage(char* topic, uint8_t* payload, unsigned int length) {
    if (haStatusTopic_ != topic) {
        return;
    }

    String message;
    message.reserve(length);
    for (unsigned int i = 0; i < length; ++i) {
        message += static_cast<char>(payload[i]);
    }

    if (message == "online") {
        Serial.println("[MQTT] Home Assistant came online - republishing discovery configs.");
        mqtt_.publish(availabilityTopic_.c_str(), "online", true);
        if (onConnected_) {
            onConnected_(*this);
        }
    }
}

bool HaMqttClient::publishSensorDiscovery(const HaSensorConfig& cfg) {
    if (!mqtt_.connected()) {
        return false;
    }

    JsonDocument doc;
    doc["name"] = cfg.name;
    doc["unique_id"] = deviceId_ + "_" + cfg.objectId;
    doc["state_topic"] = cfg.stateTopic;
    doc["value_template"] = cfg.valueTemplate;
    doc["availability_topic"] = availabilityTopic_;
    doc["payload_available"] = "online";
    doc["payload_not_available"] = "offline";

    if (cfg.deviceClass != nullptr) {
        doc["device_class"] = cfg.deviceClass;
    }
    if (cfg.stateClass != nullptr) {
        doc["state_class"] = cfg.stateClass;
    }
    if (cfg.unit != nullptr) {
        doc["unit_of_measurement"] = cfg.unit;
    }
    if (cfg.entityCategory != nullptr) {
        doc["entity_category"] = cfg.entityCategory;
    }
    if (cfg.displayPrecision >= 0) {
        doc["suggested_display_precision"] = cfg.displayPrecision;
    }

    JsonObject device = doc["device"].to<JsonObject>();
    JsonArray identifiers = device["identifiers"].to<JsonArray>();
    identifiers.add(String("landers_") + deviceId_);
    device["name"] = deviceName_;
    device["manufacturer"] = "Landers DIY";
    device["model"] = deviceModel_;
    device["sw_version"] = fwVersion_;

    String payload;
    serializeJson(doc, payload);

    const String discoveryTopic =
        String(HA_DISCOVERY_PREFIX) + "/sensor/" + deviceId_ + "/" + cfg.objectId + "/config";

    const bool ok = mqtt_.publish(discoveryTopic.c_str(), payload.c_str(), true);
    if (!ok) {
        Serial.printf("[MQTT] Failed to publish discovery for '%s' (len=%u)\n",
                      cfg.objectId,
                      static_cast<unsigned int>(payload.length()));
    }
    return ok;
}

bool HaMqttClient::publishState(const char* topic, const char* payload, bool retained) {
    if (!mqtt_.connected()) {
        return false;
    }
    return mqtt_.publish(topic, payload, retained);
}
