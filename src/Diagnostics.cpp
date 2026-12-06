#include "Diagnostics.h"

bool Diagnostics::isHealthy(const SystemInfo& info) const {
    return info.freeSramBytes() >= MIN_FREE_SRAM_BYTES;
}

const char* Diagnostics::status(const SystemInfo& info) const {
    return isHealthy(info) ? "SYSTEM OK" : "LOW MEMORY!";
}
