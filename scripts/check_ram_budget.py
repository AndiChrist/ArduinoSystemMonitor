#!/usr/bin/env python3
"""Fail the build when static SRAM usage leaves too little room at runtime.

The static figure (.data + .bss + .noinit) is not the whole story on this
board: Adafruit_SSD1306 allocates its 1 KiB frame buffer on the heap in
begin(), so it never shows up in the linker's RAM figure. The budget below
reserves that buffer, the free-SRAM threshold the firmware itself warns at,
and a margin for the call stack.

Usage: check_ram_budget.py <avr-size> <firmware.elf>
"""

import subprocess
import sys

TOTAL_SRAM = 2048            # ATmega328P
OLED_FRAME_BUFFER = 128 * 64 // 8   # heap, allocated by display.begin()
MIN_FREE_SRAM = 200          # keep in sync with Diagnostics::MIN_FREE_SRAM_BYTES
STACK_RESERVE = 128          # deepest call chain + interrupts, estimated

STATIC_SECTIONS = (".data", ".bss", ".noinit")

BUDGET = TOTAL_SRAM - OLED_FRAME_BUFFER - MIN_FREE_SRAM - STACK_RESERVE


def static_ram_bytes(avr_size, elf):
    output = subprocess.run(
        [avr_size, "-A", elf], check=True, capture_output=True, text=True
    ).stdout
    total = 0
    for line in output.splitlines():
        fields = line.split()
        if len(fields) >= 2 and fields[0] in STATIC_SECTIONS:
            total += int(fields[1])
    return total


def main():
    if len(sys.argv) != 3:
        sys.exit(__doc__)

    used = static_ram_bytes(sys.argv[1], sys.argv[2])
    print(f"Static SRAM: {used} B, budget: {BUDGET} B "
          f"(= {TOTAL_SRAM} total - {OLED_FRAME_BUFFER} OLED buffer "
          f"- {MIN_FREE_SRAM} min free - {STACK_RESERVE} stack reserve)")

    if used > BUDGET:
        print(f"::error::Static SRAM {used} B exceeds budget {BUDGET} B "
              f"by {used - BUDGET} B")
        return 1

    print(f"OK, headroom {BUDGET - used} B")
    return 0


if __name__ == "__main__":
    sys.exit(main())
