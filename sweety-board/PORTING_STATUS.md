# SWEETY port status

- [x] Select ESP32-C3 Super Mini V1.5.01 GPIO allocation (still requires physical board verification).
- [x] Add first Xiaozhi custom-board overlay source.
- [x] Use upstream NoAudioCodecDuplex for shared-clock INMP441/MAX98357A I2S.
- [x] Add I2C initialization and best-effort MPU6050 wake-up.
- [x] Add TTP223 debounced touch polling that advances the 16-step eye-expression index (not listening control).
- [x] Add standalone 128x64 SSD1306 face framebuffer module with 16 expression modes and the final status-icon placement.
- [x] Add standalone MPU6050 six-axis reader (accelerometer X/Y/Z and gyroscope X/Y/Z).
- [ ] Register SWEETY board in upstream Kconfig and CMake.
- [ ] Connect the OLED framebuffer to Xiaozhi's Display abstraction and application state events.
- [ ] Connect MPU6050 motion/tilt data to eye-expression selection.
- [ ] Confirm audio full-duplex implementation against the current upstream ESP-IDF API.
- [ ] Compile with the upstream supported ESP-IDF toolchain.
- [ ] Hardware-test audio, touch, OLED, sensor and Agent Console registration.

The new OLED and MPU6050 modules are building blocks only; they are not yet
connected to the Xiaozhi board class. The board class currently returns
NoDisplay. No firmware binary has been built or hardware-tested. Do not flash
until integration and build checks pass.
