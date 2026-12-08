#include "SystemMonitor.h"

SystemMonitor::SystemMonitor(DisplayManager& displayManager)
    : display(displayManager),
      scheduler(PAGE_COUNT, PAGE_INTERVAL_MS) {
}

void SystemMonitor::begin() {
    if (!display.begin()) {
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
    switch (scheduler.currentPage()) {
        case 1:
            display.showResources(info);
            break;
        case 2:
            display.showHardware(info);
            break;
        case 3:
            display.showDiagnostics(diagnostics, info);
            break;
        case 0:
        default:
            display.showFirmware(info);
            break;
    }
}
