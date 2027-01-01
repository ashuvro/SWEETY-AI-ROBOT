# SWEETY Xiaozhi overlay

Copy `main/boards/sweety-c3/` into the upstream `78/xiaozhi-esp32` repository.

This first board implementation uses the upstream `NoAudioCodecDuplex` backend. That is intentional: ESP32-C3 has a single I2S controller, so the INMP441 microphone and MAX98357A speaker must share BCLK and WS in a full-duplex channel pair.

## Required upstream registration

1. Add a `BOARD_TYPE_SWEETY_C3` Kconfig choice entry in `main/Kconfig.projbuild`, dependent on `IDF_TARGET_ESP32C3`.
2. Add the matching `CONFIG_BOARD_TYPE_SWEETY_C3` branch to `main/CMakeLists.txt`, selecting `sweety-c3`.
3. Add the board source to the board-specific source list, and add `main/boards/sweety-c3` as an include directory.
4. Select target `esp32c3` and build using the upstream supported ESP-IDF version.

## GPIO map

| Signal | GPIO |
|---|---:|
| INMP441 SCK + MAX98357A BCLK | 0 |
| INMP441 WS + MAX98357A LRC | 1 |
| MAX98357A DIN | 3 |
| INMP441 SD | 4 |
| OLED SDA + MPU6050 SDA | 5 |
| OLED SCL + MPU6050 SCL | 6 |
| TTP223 OUT | 7 |
| MPU6050 INT | 10 (not used by this first driver) |

## Important incomplete items

- The current C++ board class initializes the I2C bus, wakes the MPU6050 if detected, and debounces TTP223 press events to advance a 0–15 eye-expression index. TTP223 does not control listening. The eye index is exposed by `GetTouchExpression()` for the pending OLED integration.
- The OLED is deliberately returned as `NoDisplay` for this first compile-safe baseline. The eyes-only SSD1306 renderer is not yet integrated.
- MPU6050 motion/tilt-driven eye expressions are not yet implemented.
- This overlay has not been compiled with ESP-IDF or tested on physical hardware. Do not flash it yet.
