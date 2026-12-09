# ArduinoSystemMonitor

A small Arduino Nano (ATmega328P) system monitor using a 128x64 SSD1306 I2C OLED.

## Features

The OLED automatically rotates through four pages every four seconds:

1. **Firmware** — firmware version, build date/time, CPU clock and uptime.
2. **Resources** — free SRAM and total SRAM, EEPROM and Flash capacities.
3. **Hardware** — target, CPU clock and analog input A0.
4. **Diagnostics** — basic low-free-SRAM warning.

The display is updated without `delay()` in the main application loop.

## Hardware

Target: classic Arduino Nano with ATmega328P, 16 MHz.

| SSD1306 | Arduino Nano |
|---|---|
| GND | GND |
| VCC | 3.3V or 5V, according to your module |
| SDA | A4 |
| SCL | A5 |

The default I2C address is `0x3C`. Change `OLED_ADDRESS` in
`src/DisplayManager.h` if your module uses `0x3D`.

## Build

Install [PlatformIO](https://platformio.org/) and run:

```bash
pio run
```

Upload:

```bash
pio run --target upload
```

Serial monitor:

```bash
pio device monitor
```

## Tests and CI

The GitHub Actions workflow runs on pull requests and on pushes to `master`.
All three jobs must pass.

**Component tests (host).** The hardware-independent logic lives in
`lib/MonitorCore` (page rotation, low-memory rule) and is tested with Unity
on the host, with time injected instead of read from `millis()`:

```bash
pio test -e native
```

This covers cases that are impractical on real hardware, such as the
`millis()` rollover after ~49.7 days.

**Firmware build + SRAM budget.** Builds the Nano firmware and fails if
static SRAM exceeds the budget in `scripts/check_ram_budget.py`. PlatformIO's
RAM figure understates real use: the SSD1306 driver allocates its 1 KiB frame
buffer on the heap at runtime. The budget therefore reserves that buffer, the
200-byte diagnostic threshold and a stack margin:

```bash
pio run
python3 scripts/check_ram_budget.py \
  ~/.platformio/packages/toolchain-atmelavr/bin/avr-size \
  .pio/build/nanoatmega328/firmware.elf
```

**Simulation (Wokwi).** The firmware built by the previous job runs on a
simulated Nano with a simulated SSD1306 ([Wokwi CI](https://docs.wokwi.com/wokwi-ci/getting-started)).
The scenario `test/wokwi/page_rotation.test.yaml` waits for every page and the
wrap back to the first one, and saves a screenshot of each page. Screenshots
and the serial log are uploaded as the `wokwi-evidence` artifact. Needs the
repository secret `WOKWI_CLI_TOKEN`; without it the job fails on purpose.
Simulation time counts against the Wokwi CI quota (~20 s per run).

## Serial log

At 9600 baud the firmware reports its state. The simulator test depends on
this format:

```
BOOT ArduinoSystemMonitor 1.0.0
PAGE 1/4 FIRMWARE
PAGE 2/4 RESOURCES
PAGE 3/4 HARDWARE
PAGE 4/4 DIAGNOSTICS
ERROR OLED init failed      (only if the display does not respond)
```

## Board check

`scripts/clock_check.py` measures how accurate a board's clock is. It
timestamps the firmware's `PAGE` lines for about a minute and compares them
with the host clock. A crystal is within ~0.005 %, a ceramic resonator
within ~0.5 %. The deviation also tells two otherwise identical clone boards
apart. Opening the port resets the board; nothing is written to it.

```bash
~/.platformio/penv/bin/python scripts/clock_check.py /dev/ttyUSB0
```

## Configuration

Set the firmware version in `platformio.ini`:

```ini
-D FW_VERSION=\"1.0.0\"
```

## Notes and limitations

- SRAM free space is a runtime estimate; the value changes as the stack and heap change.
- Total SRAM, EEPROM and Flash are read from AVR device definitions, not hard-coded display strings.
- The current implementation targets the ATmega328P. It is not yet portable to every Nano variant.
- The analog A0 value is a raw ADC reading (0–1023), not a voltage.
- The SSD1306 is monochrome. `SSD1306_WHITE` means pixel on.
- The diagnostic threshold of 200 free SRAM bytes is an initial heuristic, not a universal safety guarantee.
- The classic ATmega328P Nano has no directly readable internal temperature sensor.

## License

MIT, see [LICENSE](LICENSE).
