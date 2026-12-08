#include "SystemMonitor.h"

SystemMonitor::SystemMonitor(DisplayManager& displayManager)
    : display(displayManager),
      scheduler(PAGE_COUNT, PAGE_INTERVAL_MS) {
}

// Serial log lines are a stable interface: the simulator test waits on
// them (test/wokwi). Change the format only together with the test.
void SystemMonitor::begin() {
    Serial.print(F("BOOT ArduinoSystemMonitor "));
    Serial.println(info.firmwareVersion());

    if (!display.begin()) {
        Serial.println(F("ERROR OLED init failed"));
        Serial.flush();
        display.showError();
        while (true) {
            // Halt: display initialization failed.
        }
    }

    scheduler.begin(millis());
    renderCurrentPage();
}

void SystemMonitor::update() {
    if (scheduler.update(millis())) {
        renderCurrentPage();
    }
}

void SystemMonitor::renderCurrentPage() {
    // Log after drawing, so the display already shows the page when the
    // line appears.
    switch (scheduler.currentPage()) {
        case 1:
            display.showResources(info);
            logPage(F("RESOURCES"));
            break;
        case 2:
            display.showHardware(info);
            logPage(F("HARDWARE"));
            break;
        case 3:
            display.showDiagnostics(diagnostics, info);
            logPage(F("DIAGNOSTICS"));
            break;
        case 0:
        default:
            display.showFirmware(info);
            logPage(F("FIRMWARE"));
            break;
    }
}

void SystemMonitor::logPage(const __FlashStringHelper* name) {
    Serial.print(F("PAGE "));
    Serial.print(scheduler.currentPage() + 1);
    Serial.print('/');
    Serial.print(PAGE_COUNT);
    Serial.print(' ');
    Serial.println(name);
}
