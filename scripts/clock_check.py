#!/usr/bin/env python3
"""Measure the clock accuracy of a board running this firmware.

The firmware prints "PAGE n/4 <NAME>" every 4000 ms of its own clock
(millis()). This script timestamps those lines with the host's monotonic
clock and fits a straight line through them. The slope is the board's real
page interval; its deviation from 4000 ms is the deviation of the board's
clock.

Rule of thumb: a crystal is within ~0.005 %, a ceramic resonator within
~0.5 %. Between 0.02 % and 0.05 % the result is reported as unclear.

The deviation also works as a fingerprint: two boards with the same USB
chip (CH340 has no serial number) still differ in their clock.

Opening the port resets the board (auto-reset via DTR); the firmware then
boots and starts printing. Nothing is written to the board.

Requires pyserial, which ships with PlatformIO:
    ~/.platformio/penv/bin/python scripts/clock_check.py /dev/ttyUSB0
"""

import argparse
import math
import sys
import time

import serial

NOMINAL_INTERVAL_S = 4.0     # PAGE_INTERVAL_MS in src/SystemMonitor.h
CRYSTAL_MAX_PCT = 0.02
RESONATOR_MIN_PCT = 0.05
MIN_SAMPLES = 5


def collect_page_timestamps(port, seconds):
    stamps = []
    with serial.Serial(port, 9600, timeout=0.2) as link:
        end = time.monotonic() + seconds
        while time.monotonic() < end:
            if link.readline().startswith(b"PAGE"):
                stamps.append(time.monotonic())
    return stamps


def fit_interval(stamps):
    """Least-squares slope and its standard error, in seconds."""
    n = len(stamps)
    mean_x = (n - 1) / 2
    mean_y = sum(stamps) / n
    sxx = sum((x - mean_x) ** 2 for x in range(n))
    slope = sum((x - mean_x) * (y - mean_y)
                for x, y in enumerate(stamps)) / sxx
    intercept = mean_y - slope * mean_x
    residuals = [y - (intercept + slope * x) for x, y in enumerate(stamps)]
    std_error = math.sqrt(sum(r * r for r in residuals) / (n - 2) / sxx)
    return slope, std_error


def classify(deviation_pct):
    magnitude = abs(deviation_pct)
    if magnitude < CRYSTAL_MAX_PCT:
        return "crystal"
    if magnitude > RESONATOR_MIN_PCT:
        return "ceramic resonator"
    return "unclear (between crystal and resonator range)"


def main():
    parser = argparse.ArgumentParser(
        description="Measure a board's clock accuracy from its PAGE log.")
    parser.add_argument("port", help="serial port, e.g. /dev/ttyUSB0")
    parser.add_argument("--seconds", type=float, default=65,
                        help="measurement duration (default: 65)")
    args = parser.parse_args()

    stamps = collect_page_timestamps(args.port, args.seconds)
    if len(stamps) < MIN_SAMPLES:
        sys.exit(f"Only {len(stamps)} PAGE lines received; need at least "
                 f"{MIN_SAMPLES}. Is this firmware running on {args.port}?")

    interval, std_error = fit_interval(stamps)
    deviation_pct = (interval / NOMINAL_INTERVAL_S - 1) * 100
    error_pct = std_error / NOMINAL_INTERVAL_S * 100
    drift_s_per_day = deviation_pct / 100 * 86400

    print(f"Page changes:   {len(stamps)}")
    print(f"Interval:       {interval * 1000:.2f} ms "
          f"(nominal {NOMINAL_INTERVAL_S * 1000:.0f} ms)")
    print(f"Deviation:      {deviation_pct:+.3f} % (+/- {error_pct:.3f} %)")
    print(f"Uptime drift:   {drift_s_per_day:+.0f} s per day "
          f"(+ = board runs slow)")
    print(f"Clock source:   {classify(deviation_pct)}")


if __name__ == "__main__":
    main()
