#include "PageScheduler.h"

PageScheduler::PageScheduler(uint8_t pageCount, uint32_t intervalMs)
    : pageCount(pageCount),
      intervalMs(intervalMs),
      page(0),
      lastChangeMs(0) {
}

void PageScheduler::begin(uint32_t nowMs) {
    page = 0;
    lastChangeMs = nowMs;
}

bool PageScheduler::update(uint32_t nowMs) {
    // Unsigned subtraction is rollover-safe.
    if (static_cast<uint32_t>(nowMs - lastChangeMs) < intervalMs) {
        return false;
    }

    lastChangeMs = nowMs;
    page = static_cast<uint8_t>((page + 1) % pageCount);
    return true;
}

uint8_t PageScheduler::currentPage() const {
    return page;
}
