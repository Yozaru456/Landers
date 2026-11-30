#include <Arduino.h>
#include <ArduinoJson.h>
#include <Wire.h>
#include <vector>

#include "config.h"
#include "core/HaMqttClient.h"
#include "core/SensorBase.h"
#include "core/WifiManager.h"

#if ENABLE_SENSOR_SCD4X
#include "sensors/Scd4xSensor.h"
#endif

#if ENABLE_DISPLAY_OLED
#include "display/OledDisplay.h"
#endif

namespace {

#if ENABLE_NETWORK
WifiManager wifiManager;
unsigned long lastDiagPublishMs = 0;
constexpr unsigned long kDiagPublishIntervalMs = 60000;
#endif
HaMqttClient mqttClient;
std::vector<SensorBase*> sensors;

#if ENABLE_SENSOR_SCD4X
Scd4xSensor scd4xSensor;
#endif

#if ENABLE_DISPLAY_OLED
OledDisplay oledDisplay(Wire1);
#endif

bool co2AlertActive = false;

void setupAlertLed() {
#if CO2_ALERT_LED_PIN >= 0
    pinMode(CO2_ALERT_LED_PIN, OUTPUT);
    digitalWrite(CO2_ALERT_LED_PIN, LOW);

    // Short startup blink test so you can verify the LED wiring immediately
    for (int i = 0; i < 2; ++i) {
        digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        delay(200);
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        delay(200);
    }

    Serial.printf("[LED] CO2 alert LED ready on GPIO%d (ON >= %d ppm, OFF <= %d ppm)\n",
                  CO2_ALERT_LED_PIN,
                  CO2_ALERT_HIGH_PPM,
                  CO2_ALERT_LOW_PPM);
#endif
}

void updateCo2AlertLed() {
#if ENABLE_SENSOR_SCD4X && (CO2_ALERT_LED_PIN >= 0)
    if (!scd4xSensor.hasValidReading()) {
        return;
    }

    const uint16_t co2 = scd4xSensor.co2Ppm();
    if (!co2AlertActive && co2 >= CO2_ALERT_HIGH_PPM) {
        co2AlertActive = true;
        digitalWrite(CO2_ALERT_LED_PIN, HIGH);
        Serial.printf("[LED] CO2 HIGH (%u ppm >= %d ppm) -> LED ON\n",
                      co2,
                      CO2_ALERT_HIGH_PPM);
    } else if (co2AlertActive && co2 <= CO2_ALERT_LOW_PPM) {
        co2AlertActive = false;
        digitalWrite(CO2_ALERT_LED_PIN, LOW);
        Serial.printf("[LED] CO2 OK (%u ppm <= %d ppm) -> LED OFF\n",
                      co2,
                      CO2_ALERT_LOW_PPM);
    }
#endif
}

void scanI2cBus() {
    Serial.printf("[I2C] Scanning bus (SDA=GPIO%d, SCL=GPIO%d)...\n",
                  I2C_SDA_PIN,
                  I2C_SCL_PIN);

    uint8_t foundCount = 0;
    for (uint8_t addr = 1; addr < 127; ++addr) {
        Wire.beginTransmission(addr);
        if (Wire.endTransmission() == 0) {
            ++foundCount;
            Serial.printf("[I2C] Found device at 0x%02X", addr);
            if (addr == 0x62) {
                Serial.print(" (Sensirion SCD40/SCD41)");
            }
            Serial.println();
        }
    }

    if (foundCount == 0) {
        Serial.println("[I2C] WARNING: No I2C devices found! Check wiring (SDA/SCL/3V3/GND).");
    }
}

#if ENABLE_NETWORK
void publishDiagnosticsDiscovery(HaMqttClient& mqtt) {
    const String diagTopic = mqtt.buildTopic("diagnostics/state");

    HaSensorConfig rssiCfg;
    rssiCfg.objectId = "wifi_rssi";
    rssiCfg.name = "WLAN Signal";
    rssiCfg.stateTopic = diagTopic.c_str();
    rssiCfg.valueTemplate = "{{ value_json.rssi }}";
    rssiCfg.deviceClass = "signal_strength";
    rssiCfg.stateClass = "measurement";
    rssiCfg.unit = "dBm";
    rssiCfg.entityCategory = "diagnostic";
    rssiCfg.displayPrecision = 0;
    mqtt.publishSensorDiscovery(rssiCfg);
}

void publishDiagnosticsState(HaMqttClient& mqtt) {
    JsonDocument doc;
    doc["rssi"] = wifiManager.getRssi();

    String payload;
    serializeJson(doc, payload);

    const String diagTopic = mqtt.buildTopic("diagnostics/state");
    mqtt.publishState(diagTopic.c_str(), payload.c_str(), false);
}
#endif

void registerSensors() {
#if ENABLE_SENSOR_SCD4X
    sensors.push_back(&scd4xSensor);
#endif
}

}  // namespace

void setup() {
    Serial.begin(115200);
    delay(500);

    Serial.println();
    Serial.println("========================================");
    Serial.printf(" Landers Firmware v%s (%s)\n", LANDER_FW_VERSION, ESP.getChipModel());
    Serial.printf(" Device: %s (%s)\n", LANDER_NAME, LANDER_ID);
    Serial.printf(" Model : %s\n", LANDER_MODEL);
    Serial.println("========================================");

    setupAlertLed();

#if ENABLE_DISPLAY_OLED
    Wire1.begin(OLED_SDA_PIN, OLED_SCL_PIN, 100000);
    if (oledDisplay.begin()) {
        oledDisplay.showStartup("LANDERS", "CO2 Sensor startet...");
    }
#endif

    // SCD4x needs up to ~1000 ms after power-on before responding on I2C
    delay(300);
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN, I2C_CLOCK_HZ);
    scanI2cBus();

    registerSensors();
    for (SensorBase* sensor : sensors) {
        Serial.printf("[Init] Starting sensor '%s'...\n", sensor->name());
        sensor->begin();
    }

#if ENABLE_NETWORK
    wifiManager.begin(WIFI_SSID, WIFI_PASSWORD, LANDER_ID);

    mqttClient.begin(MQTT_HOST,
                     MQTT_PORT,
                     MQTT_USER,
                     MQTT_PASSWORD,
                     LANDER_ID,
                     LANDER_NAME,
                     LANDER_MODEL,
                     LANDER_FW_VERSION);

    mqttClient.setOnConnected([](HaMqttClient& mqtt) {
        publishDiagnosticsDiscovery(mqtt);
        for (SensorBase* sensor : sensors) {
            sensor->publishDiscovery(mqtt);
        }
        publishDiagnosticsState(mqtt);
        lastDiagPublishMs = millis();
    });
#else
    Serial.println("[Mode] Dry-run mode active (WiFi/MQTT disabled).");
#endif
}

void loop() {
#if ENABLE_NETWORK
    wifiManager.loop();
    mqttClient.loop(wifiManager.isConnected());
#endif

    for (SensorBase* sensor : sensors) {
        sensor->loop(mqttClient);
    }

    updateCo2AlertLed();

#if ENABLE_DISPLAY_OLED && ENABLE_SENSOR_SCD4X
    oledDisplay.update(scd4xSensor.hasValidReading(),
                       scd4xSensor.co2Ppm(),
                       scd4xSensor.temperatureC(),
                       scd4xSensor.humidityPct());
#endif

#if ENABLE_NETWORK
    if (mqttClient.isConnected() &&
        (millis() - lastDiagPublishMs >= kDiagPublishIntervalMs)) {
        lastDiagPublishMs = millis();
        publishDiagnosticsState(mqtt);
    }
#endif
}
