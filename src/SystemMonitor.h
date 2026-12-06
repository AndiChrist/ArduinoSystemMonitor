#pragma once

#include <Arduino.h>

#include "Diagnostics.h"
#include "DisplayManager.h"
#include "SystemInfo.h"

class SystemMonitor {
public:
    explicit SystemMonitor(DisplayManager& display);

    void begin();
    void update();

private:
    static constexpr uint8_t PAGE_COUNT = 4;
    static constexpr unsigned long PAGE_INTERVAL_MS = 4000UL;

    SystemInfo info;
    Diagnostics diagnostics;
    DisplayManager& display;

    uint8_t currentPage;
    unsigned long lastPageChange;

    void renderCurrentPage();
};
