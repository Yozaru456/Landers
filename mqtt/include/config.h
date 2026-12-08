#pragma once

// Load user credentials from include/secrets.h (ignored by Git).
// Copy include/secrets.example.h -> include/secrets.h and fill in your values.
#if __has_include("secrets.h")
#include "secrets.h"
#else
#warning "include/secrets.h not found - falling back to secrets.example.h placeholder values"
#include "secrets.example.h"
#endif

// Lander profiles (selected via platformio.ini build_flags)
#if defined(LANDER_PROFILE_CO2)
#define LANDER_ID "lander_co2_01"
#define LANDER_NAME "Lander CO2"
#define LANDER_MODEL "Moonlander CO2 (SCD4x)"
#define ENABLE_SENSOR_SCD4X 1
#define ENABLE_DISPLAY_OLED 1
#endif

// Firmware & device metadata defaults
#ifndef LANDER_FW_VERSION
#define LANDER_FW_VERSION "0.1.0"
#endif

#ifndef LANDER_ID
#define LANDER_ID "lander_01"
#endif

#ifndef LANDER_NAME
#define LANDER_NAME "Lander 01"
#endif

#ifndef LANDER_MODEL
#define LANDER_MODEL "Moonlander ESP32"
#endif

// I2C pin configuration (ESP32 DevKit V1 standard I2C: D21 = GPIO 21, D22 = GPIO 22)
#ifndef I2C_SDA_PIN
#define I2C_SDA_PIN 21
#endif

#ifndef I2C_SCL_PIN
#define I2C_SCL_PIN 22
#endif

#ifndef I2C_CLOCK_HZ
#define I2C_CLOCK_HZ 100000
#endif

// Set to 1 for SCD4x 30s low-power periodic measurement (lower current draw)
#ifndef SCD4X_LOW_POWER_MODE
#define SCD4X_LOW_POWER_MODE 0
#endif

// Telemetry & reconnect intervals
#ifndef PUBLISH_INTERVAL_MS
#define PUBLISH_INTERVAL_MS 15000
#endif

#ifndef WIFI_RECONNECT_INTERVAL_MS
#define WIFI_RECONNECT_INTERVAL_MS 10000
#endif

#ifndef MQTT_RECONNECT_INTERVAL_MS
#define MQTT_RECONNECT_INTERVAL_MS 5000
#endif

#ifndef HA_DISCOVERY_PREFIX
#define HA_DISCOVERY_PREFIX "homeassistant"
#endif

// Active sensor & display feature flags (configured per environment in platformio.ini)
#ifndef ENABLE_SENSOR_SCD4X
#define ENABLE_SENSOR_SCD4X 0
#endif

#ifndef ENABLE_DISPLAY_OLED
#define ENABLE_DISPLAY_OLED 0
#endif

// 0.96" OLED display on secondary I2C bus (Wire1: D18 = SDA, D19 = SCL)
#ifndef OLED_SDA_PIN
#define OLED_SDA_PIN 18
#endif

#ifndef OLED_SCL_PIN
#define OLED_SCL_PIN 19
#endif

#ifndef OLED_WIDTH
#define OLED_WIDTH 128
#endif

#ifndef OLED_HEIGHT
#define OLED_HEIGHT 64
#endif

#ifndef OLED_PAGE_INTERVAL_MS
#define OLED_PAGE_INTERVAL_MS 4000
#endif

// Set to 0 for local dry-run testing without WiFi / Home Assistant MQTT
#ifndef ENABLE_NETWORK
#define ENABLE_NETWORK 1
#endif

// CO2 alert LED configuration (ESP32 DevKit V1: D16 = GPIO 16, set -1 to disable)
#ifndef CO2_ALERT_LED_PIN
#define CO2_ALERT_LED_PIN 16
#endif

// Hysteresis thresholds to avoid LED flickering around the limit
#ifndef CO2_ALERT_HIGH_PPM
#define CO2_ALERT_HIGH_PPM 1000
#endif

#ifndef CO2_ALERT_LOW_PPM
#define CO2_ALERT_LOW_PPM 950
#endif
