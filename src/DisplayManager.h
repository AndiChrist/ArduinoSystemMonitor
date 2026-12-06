#pragma once

#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#include "Diagnostics.h"
#include "SystemInfo.h"

class DisplayManager {
public:
    DisplayManager();

    bool begin();
    void showFirmware(const SystemInfo& info);
    void showResources(const SystemInfo& info);
    void showHardware(const SystemInfo& info);
    void showDiagnostics(const Diagnostics& diagnostics,
                         const SystemInfo& info);
    void showError();

private:
    static constexpr uint8_t SCREEN_WIDTH = 128;
    static constexpr uint8_t SCREEN_HEIGHT = 64;
    static constexpr uint8_t OLED_ADDRESS = 0x3C;

    Adafruit_SSD1306 display;
    void drawHeader(const __FlashStringHelper* title);
};
