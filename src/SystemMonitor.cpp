#include "SystemMonitor.h"

SystemMonitor::SystemMonitor(DisplayManager& displayManager)
    : display(displayManager),
      currentPage(0),
      lastPageChange(0) {
}

void SystemMonitor::begin() {
    if (!display.begin()) {
        display.showError();
        while (true) {
            // Halt: display initialization failed.
        }
    }

    lastPageChange = millis();
    renderCurrentPage();
}

void SystemMonitor::update() {
    const unsigned long now = millis();

    // Subtraction is rollover-safe for unsigned millis() values.
    if (now - lastPageChange >= PAGE_INTERVAL_MS) {
        lastPageChange = now;
        currentPage = (currentPage + 1) % PAGE_COUNT;
        renderCurrentPage();
    }
}

void SystemMonitor::renderCurrentPage() {
    switch (currentPage) {
        case 0:
            display.showFirmware(info);
            break;
        case 1:
            display.showResources(info);
            break;
        case 2:
            display.showHardware(info);
            break;
        case 3:
            display.showDiagnostics(diagnostics, info);
            break;
        default:
            currentPage = 0;
            display.showFirmware(info);
            break;
    }
}
