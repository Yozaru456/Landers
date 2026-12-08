#pragma once

// Firmware metadata
#ifndef LANDER_FW_VERSION
#define LANDER_FW_VERSION "0.2.0-offline"
#endif

// Primary I2C Bus (Wire): Sensirion SCD40 / SCD41 (and OLED when OLED_USE_SHARED_I2C=1)
#ifndef I2C_SDA_PIN
#define I2C_SDA_PIN 20
#endif

#ifndef I2C_SCL_PIN
#define I2C_SCL_PIN 21
#endif

#ifndef I2C_CLOCK_HZ
#define I2C_CLOCK_HZ 100000
#endif

// Set to 1 for SCD4x 30s low-power periodic measurement (lower current draw)
#ifndef SCD4X_LOW_POWER_MODE
#define SCD4X_LOW_POWER_MODE 0
#endif

// 0.96" SSD1306 OLED display
// On ESP32-C3 (only 1 I2C controller), OLED shares Wire with the SCD4x (0x3C vs 0x62).
#ifndef OLED_USE_SHARED_I2C
#define OLED_USE_SHARED_I2C 1
#endif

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

// Addressable WS2812B / NeoPixel strip (e.g. 3 LEDs on GPIO 10 via 330 Ohm)
#ifndef ENABLE_NEOPIXEL
#define ENABLE_NEOPIXEL 1
#endif

#ifndef NEOPIXEL_PIN
#define NEOPIXEL_PIN 10
#endif

#ifndef NEOPIXEL_COUNT
#define NEOPIXEL_COUNT 3
#endif

// Overall NeoPixel brightness (0..255; ~60 is bright indoors without glaring)
#ifndef NEOPIXEL_BRIGHTNESS
#define NEOPIXEL_BRIGHTNESS 60
#endif

// 0 = GRB (standard WS2812B), 1 = RGB (PL9823)
#ifndef NEOPIXEL_ORDER_RGB
#define NEOPIXEL_ORDER_RGB 0
#endif

// Legacy 3-pin Common-Anode RGB LED (used only when ENABLE_NEOPIXEL=0 and ENABLE_RGB_LED=1)
#ifndef ENABLE_RGB_LED
#define ENABLE_RGB_LED 0
#endif

#ifndef RGB_LED_COMMON_ANODE
#define RGB_LED_COMMON_ANODE 1
#endif

#ifndef RGB_LED_R_PIN
#define RGB_LED_R_PIN 3
#endif

#ifndef RGB_LED_G_PIN
#define RGB_LED_G_PIN 4
#endif

#ifndef RGB_LED_B_PIN
#define RGB_LED_B_PIN 5
#endif

// Fallback single-color alert LED (used when ENABLE_RGB_LED=0; set -1 to disable)
#ifndef CO2_ALERT_LED_PIN
#define CO2_ALERT_LED_PIN -1
#endif

// External capacitive touch sensor (e.g. TTP223 on GPIO 1; set -1 to disable)
#ifndef TOUCH_PIN
#define TOUCH_PIN 1
#endif

// TTP223 outputs HIGH when touched (set 0 for active-LOW touch/button modules)
#ifndef TOUCH_ACTIVE_HIGH
#define TOUCH_ACTIVE_HIGH 1
#endif

#ifndef TOUCH_LONG_PRESS_MS
#define TOUCH_LONG_PRESS_MS 1200
#endif

// CO2 thresholds (tight 10 ppm hysteresis for fast stage transitions without flicker)
#ifndef CO2_WARN_HIGH_PPM
#define CO2_WARN_HIGH_PPM 1000
#endif

#ifndef CO2_WARN_LOW_PPM
#define CO2_WARN_LOW_PPM 990
#endif

#ifndef CO2_ALARM_HIGH_PPM
#define CO2_ALARM_HIGH_PPM 1300
#endif

#ifndef CO2_ALARM_LOW_PPM
#define CO2_ALARM_LOW_PPM 1290
#endif
