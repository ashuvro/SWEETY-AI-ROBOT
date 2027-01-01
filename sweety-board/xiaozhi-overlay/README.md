# SWEETY Xiaozhi overlay

Copy the complete `sweety-c3/` directory into the upstream
`78/xiaozhi-esp32/main/boards/` directory. It now contains the board source,
SSD1306 face renderer, and OLED Display adapter, so no external header copy is
needed.

## Required upstream registration

1. Add a `BOARD_TYPE_SWEETY_C3` Kconfig choice entry in
   `main/Kconfig.projbuild`, dependent on `IDF_TARGET_ESP32C3`.
2. Add the matching `CONFIG_BOARD_TYPE_SWEETY_C3` branch to
   `main/CMakeLists.txt`, selecting `sweety-c3`.
3. Add the board source to the board-specific source list, and add
   `main/boards/sweety-c3` as an include directory.
4. Select target `esp32c3` and build using the upstream supported ESP-IDF
   version.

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

## Current integration status

- SSD1306 OLED is connected to the Xiaozhi `Display` abstraction and draws
  the 16-mode eyes-only face.
- TTP223 press events advance the eye mood. Touch does not start or stop
  listening.
- MPU6050 is initialized when detected; six-axis sampling is not yet connected
  to expression logic.
- Wi-Fi and battery indicators have renderer setters, but live application
  state is not yet connected to them.
- The upstream Kconfig/CMake registration, ESP-IDF build, and hardware tests
  remain outstanding. Do not flash until the build succeeds and the GPIO/audio
  paths are verified.
