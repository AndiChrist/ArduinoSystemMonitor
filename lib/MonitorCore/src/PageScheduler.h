#pragma once

#include <stdint.h>

// Decides when the display advances to the next page.
// Time is passed in by the caller (millis() on the device, a fixed value
// in tests), so the logic is deterministic and testable on the host.
// uint32_t matches the width of millis() on AVR, so the rollover
// behaviour is identical on the host and on the device.
class PageScheduler {
public:
    PageScheduler(uint8_t pageCount, uint32_t intervalMs);

    void begin(uint32_t nowMs);

    // Returns true when the page advanced.
    bool update(uint32_t nowMs);

    uint8_t currentPage() const;

private:
    const uint8_t pageCount;
    const uint32_t intervalMs;
    uint8_t page;
    uint32_t lastChangeMs;
};
