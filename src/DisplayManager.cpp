#include "DisplayManager.h"

DisplayManager::DisplayManager()
    : display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1) {
}

bool DisplayManager::begin() {
    if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDRESS)) {
        return false;
    }

    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setTextWrap(false);
    display.display();
    return true;
}

void DisplayManager::drawHeader(const __FlashStringHelper* title) {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(title);
    display.println(F("---------------------"));
}

void DisplayManager::showFirmware(const SystemInfo& info) {
    drawHeader(F("FIRMWARE"));

    display.print(F("Version: "));
    display.println(info.firmwareVersion());
    display.print(F("Build: "));
    display.println(info.buildDate());
    display.print(F("Time: "));
    display.println(info.buildTime());
    display.print(F("CPU: "));
    display.print(info.cpuHz() / 1000000UL);
    display.println(F(" MHz"));
    display.print(F("Uptime: "));
    display.print(info.uptimeSeconds());
    display.println(F(" sec"));

    display.display();
}

void DisplayManager::showResources(const SystemInfo& info) {
    drawHeader(F("RESOURCES"));

    display.print(F("Free SRAM: "));
    display.print(info.freeSramBytes());
    display.println(F(" B"));

    display.print(F("Total SRAM: "));
    display.print(info.totalSramBytes());
    display.println(F(" B"));

    display.print(F("EEPROM: "));
    display.print(info.totalEepromBytes());
    display.println(F(" B"));

    display.print(F("Flash: "));
    display.print(info.totalFlashBytes() / 1024UL);
    display.println(F(" KB"));

    display.display();
}

void DisplayManager::showHardware(const SystemInfo& info) {
    drawHeader(F("HARDWARE"));

    display.println(F("Target: ATmega328P"));
    display.print(F("CPU: "));
    display.print(info.cpuHz() / 1000000UL);
    display.println(F(" MHz"));

    display.print(F("Analog A0: "));
    display.println(info.analogA0());

    display.println(F("Display: SSD1306"));
    display.println(F("Interface: I2C"));

    display.display();
}

void DisplayManager::showDiagnostics(const Diagnostics& diagnostics,
                                     const SystemInfo& info) {
    drawHeader(F("DIAGNOSTICS"));

    // Sample once so the shown value and the verdict always agree.
    const int freeSram = info.freeSramBytes();

    display.print(F("Free SRAM: "));
    display.print(freeSram);
    display.println(F(" B"));

    display.println();
    display.println(diagnostics.status(freeSram));

    display.display();
}

void DisplayManager::showError() {
    display.clearDisplay();
    display.setCursor(0, 0);
    display.println(F("OLED ERROR"));
    display.println(F("Check I2C wiring"));
    display.display();
}
