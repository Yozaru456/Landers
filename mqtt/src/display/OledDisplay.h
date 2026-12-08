#pragma once

#include "config.h"

#if ENABLE_DISPLAY_OLED

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Arduino.h>
#include <Wire.h>

class OledDisplay {
public:
    explicit OledDisplay(TwoWire& wire);

    bool begin();
    void showStartup(const char* title, const char* subtitle);
    void update(bool hasReading, uint16_t co2Ppm, float temperatureC, float humidityPct);

private:
    TwoWire& wire_;
    Adafruit_SSD1306 display_;
    bool ready_ = false;
    uint8_t address_ = 0x3C;

    uint8_t currentPage_ = 0;
    unsigned long lastPageSwitchMs_ = 0;
    unsigned long lastRedrawMs_ = 0;
    bool showedWaiting_ = false;

    static constexpr uint8_t kPageCount = 3;
    static constexpr unsigned long kRedrawIntervalMs = 500;

    uint8_t detectAddress();
    void drawHeader(const char* title, const char* badge, uint8_t pageIndex);
    void drawProgressBar(unsigned long elapsedMs);
    void drawCo2Page(uint16_t co2Ppm, unsigned long elapsedMs);
    void drawTemperaturePage(float temperatureC, unsigned long elapsedMs);
    void drawHumidityPage(float humidityPct, unsigned long elapsedMs);
    void drawWaitingScreen();
};

#endif
