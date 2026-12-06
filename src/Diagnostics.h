#pragma once

#include "SystemInfo.h"

class Diagnostics {
public:
    static constexpr int MIN_FREE_SRAM_BYTES = 200;

    bool isHealthy(const SystemInfo& info) const;
    const char* status(const SystemInfo& info) const;
};
