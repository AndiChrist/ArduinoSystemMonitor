// Component tests for the low-memory diagnostic.
//
// Requirement: README "Features" #4 - Diagnostics page warns when free
// SRAM drops below 200 bytes.
// Scope: @level:component @domain:diagnostics

#include <unity.h>

#include "Diagnostics.h"

void setUp() {}
void tearDown() {}

static const Diagnostics diagnostics;

void free_sram_at_threshold_is_reported_healthy() {
    TEST_ASSERT_TRUE(diagnostics.isHealthy(Diagnostics::MIN_FREE_SRAM_BYTES));
    TEST_ASSERT_EQUAL_STRING("SYSTEM OK",
                             diagnostics.status(Diagnostics::MIN_FREE_SRAM_BYTES));
}

void free_sram_one_byte_below_threshold_is_reported_low() {
    const int belowThreshold = Diagnostics::MIN_FREE_SRAM_BYTES - 1;

    TEST_ASSERT_FALSE(diagnostics.isHealthy(belowThreshold));
    TEST_ASSERT_EQUAL_STRING("LOW MEMORY!", diagnostics.status(belowThreshold));
}

// Heap and stack overlapping yields a negative estimate.
void negative_free_sram_is_reported_low() {
    TEST_ASSERT_FALSE(diagnostics.isHealthy(-1));
    TEST_ASSERT_EQUAL_STRING("LOW MEMORY!", diagnostics.status(-1));
}

int main() {
    UNITY_BEGIN();
    RUN_TEST(free_sram_at_threshold_is_reported_healthy);
    RUN_TEST(free_sram_one_byte_below_threshold_is_reported_low);
    RUN_TEST(negative_free_sram_is_reported_low);
    return UNITY_END();
}
