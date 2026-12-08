// Component tests for the page rotation.
//
// Requirement: README "Features" - the OLED rotates through four pages
// every four seconds, without delay().
// Scope: @level:component @domain:display-rotation
//
// Time is injected, never read from a clock: every test is deterministic.

#include <stdint.h>
#include <unity.h>

#include "PageScheduler.h"

static const uint8_t PAGE_COUNT = 4;
static const uint32_t INTERVAL_MS = 4000;

void setUp() {}
void tearDown() {}

void monitor_starts_on_first_page() {
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(1000);

    TEST_ASSERT_EQUAL_UINT8(0, scheduler.currentPage());
}

void page_stays_before_interval_has_elapsed() {
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(1000);

    TEST_ASSERT_FALSE(scheduler.update(1000 + INTERVAL_MS - 1));
    TEST_ASSERT_EQUAL_UINT8(0, scheduler.currentPage());
}

void page_advances_once_interval_has_elapsed() {
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(1000);

    TEST_ASSERT_TRUE(scheduler.update(1000 + INTERVAL_MS));
    TEST_ASSERT_EQUAL_UINT8(1, scheduler.currentPage());
}

void interval_restarts_after_each_page_change() {
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(0);
    scheduler.update(INTERVAL_MS);

    TEST_ASSERT_FALSE(scheduler.update(2 * INTERVAL_MS - 1));
    TEST_ASSERT_TRUE(scheduler.update(2 * INTERVAL_MS));
    TEST_ASSERT_EQUAL_UINT8(2, scheduler.currentPage());
}

void last_page_wraps_to_first_page() {
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(0);

    for (uint32_t step = 1; step < PAGE_COUNT; ++step) {
        scheduler.update(step * INTERVAL_MS);
    }
    TEST_ASSERT_EQUAL_UINT8(PAGE_COUNT - 1, scheduler.currentPage());

    TEST_ASSERT_TRUE(scheduler.update(PAGE_COUNT * INTERVAL_MS));
    TEST_ASSERT_EQUAL_UINT8(0, scheduler.currentPage());
}

// millis() overflows after ~49.7 days; rotation must keep working.
void rotation_continues_across_millis_rollover() {
    const uint32_t startMs = UINT32_MAX - 1000;
    PageScheduler scheduler(PAGE_COUNT, INTERVAL_MS);
    scheduler.begin(startMs);

    const uint32_t beforeOverflowMs = startMs + 500;          // no wrap yet
    const uint32_t justBeforeMs = startMs + INTERVAL_MS - 1;  // wraps past 0
    const uint32_t exactlyAtMs = startMs + INTERVAL_MS;       // wraps past 0

    TEST_ASSERT_FALSE(scheduler.update(beforeOverflowMs));
    TEST_ASSERT_FALSE(scheduler.update(justBeforeMs));
    TEST_ASSERT_TRUE(scheduler.update(exactlyAtMs));
    TEST_ASSERT_EQUAL_UINT8(1, scheduler.currentPage());
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(monitor_starts_on_first_page);
    RUN_TEST(page_stays_before_interval_has_elapsed);
    RUN_TEST(page_advances_once_interval_has_elapsed);
    RUN_TEST(interval_restarts_after_each_page_change);
    RUN_TEST(last_page_wraps_to_first_page);
    RUN_TEST(rotation_continues_across_millis_rollover);
    return UNITY_END();
}
