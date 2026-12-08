#pragma once

#include <stdint.h>

// Copy this file to "include/secrets.h" and enter your real credentials.
// "include/secrets.h" is listed in .gitignore so your passwords stay local.

// WiFi credentials (ESP32 supports 2.4 GHz WiFi only)
constexpr const char* WIFI_SSID = "DEIN_WLAN_NAME";
constexpr const char* WIFI_PASSWORD = "DEIN_WLAN_PASSWORT";

// Home Assistant MQTT broker (e.g. Mosquitto Add-on IP address)
constexpr const char* MQTT_HOST = "192.168.1.100";
constexpr uint16_t MQTT_PORT = 1883;
constexpr const char* MQTT_USER = "mqtt_user";
constexpr const char* MQTT_PASSWORD = "mqtt_password";
