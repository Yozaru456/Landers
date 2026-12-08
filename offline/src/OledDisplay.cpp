#include "OledDisplay.h"

OledDisplay::OledDisplay(TwoWire& wire)
    : wire_(wire),
      // Keep shared I2C bus at I2C_CLOCK_HZ (100 kHz) instead of SSD1306's default 400 kHz
      display_(OLED_WIDTH, OLED_HEIGHT, &wire, -1, I2C_CLOCK_HZ, I2C_CLOCK_HZ) {}

uint8_t OledDisplay::detectAddress() {
    static constexpr uint8_t kAddresses[] = {0x3C, 0x3D};
    for (uint8_t addr : kAddresses) {
        wire_.beginTransmission(addr);
        if (wire_.endTransmission() == 0) {
            return addr;
        }
    }
    return 0;
}

bool OledDisplay::begin() {
#if OLED_USE_SHARED_I2C
    const int sdaPin = I2C_SDA_PIN;
    const int sclPin = I2C_SCL_PIN;
#else
    const int sdaPin = OLED_SDA_PIN;
    const int sclPin = OLED_SCL_PIN;
#endif

    const uint8_t detected = detectAddress();
    if (detected == 0) {
        Serial.printf("[OLED] WARNING: No display found (SDA=GPIO%d, SCL=GPIO%d, addr 0x3C/0x3D).\n",
                      sdaPin,
                      sclPin);
        ready_ = false;
        return false;
    }

    address_ = detected;
    if (!display_.begin(SSD1306_SWITCHCAPVCC, address_)) {
        Serial.printf("[OLED] SSD1306 init failed at 0x%02X.\n", address_);
        ready_ = false;
        return false;
    }

    ready_ = true;
    enabled_ = true;
    display_.cp437(true);
    display_.setTextWrap(false);
    lastPageSwitchMs_ = millis();
    Serial.printf("[OLED] Ready at 0x%02X (SDA=GPIO%d, SCL=GPIO%d).\n",
                  address_,
                  sdaPin,
                  sclPin);
    return true;
}

void OledDisplay::nextPage() {
    if (!ready_) {
        return;
    }
    currentPage_ = (currentPage_ + 1) % kPageCount;
    lastPageSwitchMs_ = millis();
    lastRedrawMs_ = 0;  // Force immediate redraw
}

void OledDisplay::setEnabled(bool enabled) {
    if (!ready_ || enabled_ == enabled) {
        return;
    }
    enabled_ = enabled;
    display_.ssd1306_command(enabled_ ? SSD1306_DISPLAYON : SSD1306_DISPLAYOFF);
    if (enabled_) {
        lastPageSwitchMs_ = millis();
        lastRedrawMs_ = 0;
    }
}

void OledDisplay::showStartup(const char* title, const char* subtitle) {
    if (!ready_) {
        return;
    }

    display_.clearDisplay();
    display_.setTextColor(SSD1306_WHITE);

    display_.setTextSize(2);
    display_.setCursor(16, 12);
    display_.println(title);

    display_.drawFastHLine(0, 34, OLED_WIDTH, SSD1306_WHITE);

    display_.setTextSize(1);
    display_.setCursor(10, 44);
    display_.println(subtitle);

    display_.display();
}

void OledDisplay::drawHeader(const char* title, const char* badge, uint8_t pageIndex) {
    // Top 16px band works cleanly on both monochrome and yellow/blue dual-color 0.96" OLEDs
    display_.setTextSize(1);
    display_.setTextColor(SSD1306_WHITE);
    display_.setCursor(0, 4);
    display_.print(title);

    if (badge != nullptr && strlen(badge) > 0) {
        const int16_t badgeX = OLED_WIDTH - static_cast<int16_t>(strlen(badge) * 6) - 24;
        display_.setCursor(badgeX > 36 ? badgeX : 36, 4);
        display_.print(badge);
    }

    char pageBuf[8];
    snprintf(pageBuf, sizeof(pageBuf), "%u/%u", pageIndex + 1, kPageCount);
    display_.setCursor(OLED_WIDTH - 18, 4);
    display_.print(pageBuf);

    display_.drawFastHLine(0, 15, OLED_WIDTH, SSD1306_WHITE);
}

void OledDisplay::drawProgressBar(unsigned long elapsedMs) {
    const unsigned long clamped =
        elapsedMs > OLED_PAGE_INTERVAL_MS ? OLED_PAGE_INTERVAL_MS : elapsedMs;
    const int16_t barWidth =
        static_cast<int16_t>((clamped * OLED_WIDTH) / OLED_PAGE_INTERVAL_MS);
    display_.fillRect(0, OLED_HEIGHT - 2, barWidth, 2, SSD1306_WHITE);
}

void OledDisplay::drawWaitingScreen() {
    display_.clearDisplay();
    drawHeader("LANDER CO2", "OFFLINE", 0);

    display_.setTextSize(1);
    display_.setCursor(12, 30);
    display_.print("Warte auf Sensor...");
    display_.setCursor(24, 44);
    display_.print("(ca. 5 Sekunden)");
    display_.display();
}

void OledDisplay::drawCo2Page(uint16_t co2Ppm, unsigned long elapsedMs) {
    const char* status = "OK";
    if (co2Ppm >= CO2_ALARM_HIGH_PPM) {
        status = "ALARM!";
    } else if (co2Ppm >= CO2_WARN_HIGH_PPM) {
        status = "LUEFTEN";
    }

    display_.clearDisplay();
    drawHeader("CO2", status, 0);

    char valBuf[12];
    snprintf(valBuf, sizeof(valBuf), "%u", co2Ppm);

    display_.setTextSize(3);
    display_.setCursor(6, 26);
    display_.print(valBuf);

    const int16_t unitX = 6 + static_cast<int16_t>(strlen(valBuf) * 18) + 4;
    display_.setTextSize(1);
    display_.setCursor(unitX < 106 ? unitX : 106, 40);
    display_.print("ppm");

    drawProgressBar(elapsedMs);
    display_.display();
}

void OledDisplay::drawTemperaturePage(float temperatureC, unsigned long elapsedMs) {
    display_.clearDisplay();
    drawHeader("TEMPERATUR", nullptr, 1);

    char valBuf[12];
    snprintf(valBuf, sizeof(valBuf), "%.1f", temperatureC);

    display_.setTextSize(3);
    display_.setCursor(8, 26);
    display_.print(valBuf);

    const int16_t afterValX = 8 + static_cast<int16_t>(strlen(valBuf) * 18);
    display_.drawCircle(afterValX + 5, 29, 3, SSD1306_WHITE);
    display_.setTextSize(2);
    display_.setCursor(afterValX + 12, 28);
    display_.print("C");

    drawProgressBar(elapsedMs);
    display_.display();
}

void OledDisplay::drawHumidityPage(float humidityPct, unsigned long elapsedMs) {
    display_.clearDisplay();
    drawHeader("LUFTFEUCHTE", nullptr, 2);

    char valBuf[12];
    snprintf(valBuf, sizeof(valBuf), "%.1f", humidityPct);

    display_.setTextSize(3);
    display_.setCursor(8, 26);
    display_.print(valBuf);

    const int16_t unitX = 8 + static_cast<int16_t>(strlen(valBuf) * 18) + 6;
    display_.setTextSize(2);
    display_.setCursor(unitX < 112 ? unitX : 112, 30);
    display_.print("%");

    drawProgressBar(elapsedMs);
    display_.display();
}

void OledDisplay::update(bool hasReading,
                         uint16_t co2Ppm,
                         float temperatureC,
                         float humidityPct) {
    if (!ready_ || !enabled_) {
        return;
    }

    if (!hasReading) {
        if (!showedWaiting_) {
            showedWaiting_ = true;
            drawWaitingScreen();
        }
        return;
    }

    showedWaiting_ = false;
    const unsigned long now = millis();

    if (co2Ppm != lastCo2Ppm_) {
        lastCo2Ppm_ = co2Ppm;
        lastRedrawMs_ = 0;  // Redraw immediately when a new sensor sample arrives
    }

    if (now - lastPageSwitchMs_ >= OLED_PAGE_INTERVAL_MS) {
        lastPageSwitchMs_ = now;
        currentPage_ = (currentPage_ + 1) % kPageCount;
        lastRedrawMs_ = 0;
    }

    if (lastRedrawMs_ != 0 && (now - lastRedrawMs_ < kRedrawIntervalMs)) {
        return;
    }
    lastRedrawMs_ = now;

    const unsigned long elapsedMs = now - lastPageSwitchMs_;
    switch (currentPage_) {
        case 0:
            drawCo2Page(co2Ppm, elapsedMs);
            break;
        case 1:
            drawTemperaturePage(temperatureC, elapsedMs);
            break;
        case 2:
        default:
            drawHumidityPage(humidityPct, elapsedMs);
            break;
    }
}
