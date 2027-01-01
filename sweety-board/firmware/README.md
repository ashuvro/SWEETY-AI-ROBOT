# SWEETY firmware modules (integration stage)

This repository is the SWEETY-specific port workspace for the upstream
[78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) project.

## New modules

- `sweety-board/firmware/sweety_oled_face.h`: 128x64 SSD1306 framebuffer renderer with 16 expression modes, central eyes and small nose, no text/mouth/eyebrows, continuous battery fill at bottom-left, and exactly three Wi-Fi bars at bottom-right.
- `sweety-board/firmware/sweety_mpu6050.h`: MPU6050 initialization and six-axis accelerometer/gyroscope burst reader.

These modules are hardware-facing building blocks, not yet wired into Xiaozhi's
`Display` abstraction or the application event loop. The existing board class
still returns `NoDisplay`; therefore the OLED face is not active in a firmware
build yet. Motion data is read by the helper but not yet mapped to expressions.

## Important build status

The custom board is not yet registered in upstream `main/Kconfig.projbuild`
and `main/CMakeLists.txt`. A complete flashable firmware requires that
registration, API-compatible board integration, ESP-IDF compilation, and
physical verification of the selected GPIO map and shared I2S full-duplex path.
Do not flash the current overlay as a finished firmware.
