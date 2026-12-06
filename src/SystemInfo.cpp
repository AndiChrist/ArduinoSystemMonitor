#include "SystemInfo.h"

#include <avr/io.h>

#ifndef FW_VERSION
#define FW_VERSION "dev"
#endif

unsigned long SystemInfo::uptimeSeconds() const {
    return millis() / 1000UL;
}

int SystemInfo::freeSramBytes() const {
    extern int __heap_start;
    extern int* __brkval;

    int stackVariable;
    return reinterpret_cast<int>(&stackVariable) -
           (__brkval == nullptr
                ? reinterpret_cast<int>(&__heap_start)
                : reinterpret_cast<int>(__brkval));
}

uint16_t SystemInfo::totalSramBytes() const {
    return static_cast<uint16_t>(RAMEND - RAMSTART + 1);
}

uint16_t SystemInfo::totalEepromBytes() const {
    return static_cast<uint16_t>(E2END + 1);
}

uint32_t SystemInfo::totalFlashBytes() const {
    return static_cast<uint32_t>(FLASHEND) + 1UL;
}

int SystemInfo::analogA0() const {
    return analogRead(A0);
}

const char* SystemInfo::firmwareVersion() const {
    return FW_VERSION;
}

const char* SystemInfo::buildDate() const {
    return __DATE__;
}

const char* SystemInfo::buildTime() const {
    return __TIME__;
}

uint32_t SystemInfo::cpuHz() const {
    return F_CPU;
}
