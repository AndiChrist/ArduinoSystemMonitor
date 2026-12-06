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

The GitHub Actions workflow builds the firmware on every push and pull request.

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
