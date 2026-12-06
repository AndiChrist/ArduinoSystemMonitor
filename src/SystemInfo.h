#pragma once

#include <Arduino.h>

class SystemInfo {
public:
    unsigned long uptimeSeconds() const;
    int freeSramBytes() const;

    uint16_t totalSramBytes() const;
    uint16_t totalEepromBytes() const;
    uint32_t totalFlashBytes() const;

    int analogA0() const;

    const char* firmwareVersion() const;
    const char* buildDate() const;
    const char* buildTime() const;
    uint32_t cpuHz() const;
};
