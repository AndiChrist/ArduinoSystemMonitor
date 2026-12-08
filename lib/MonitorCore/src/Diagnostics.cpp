#include "Diagnostics.h"

bool Diagnostics::isHealthy(int freeSramBytes) const {
    return freeSramBytes >= MIN_FREE_SRAM_BYTES;
}

const char* Diagnostics::status(int freeSramBytes) const {
    return isHealthy(freeSramBytes) ? "SYSTEM OK" : "LOW MEMORY!";
}
