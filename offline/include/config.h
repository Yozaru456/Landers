#pragma once

// Firmware metadata
#ifndef LANDER_FW_VERSION
#define LANDER_FW_VERSION "0.1.0-offline"
#endif

// I2C Bus 0 (Wire): Sensirion SCD40 / SCD41 CO2 sensor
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

// I2C Bus 1 (Wire1): 0.96" SSD1306 OLED display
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

// CO2 alert LED on D16 (GPIO 16); set to -1 to disable
#ifndef CO2_ALERT_LED_PIN
#define CO2_ALERT_LED_PIN 16
#endif

// Hysteresis thresholds to prevent LED flickering around the limit
#ifndef CO2_ALERT_HIGH_PPM
#define CO2_ALERT_HIGH_PPM 1000
#endif

#ifndef CO2_ALERT_LOW_PPM
#define CO2_ALERT_LOW_PPM 950
#endif

// Severe CO2 level shown as "ALARM!" on the OLED
#ifndef CO2_ALARM_PPM
#define CO2_ALARM_PPM 1400
#endif
