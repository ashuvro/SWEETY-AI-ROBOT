# SWEETY port status

- [x] Select ESP32-C3 Super Mini V1.5.01 GPIO allocation.
- [x] Add first Xiaozhi custom-board overlay source.
- [x] Use upstream NoAudioCodecDuplex for shared-clock INMP441/MAX98357A I2S.
- [x] Add I2C initialization and best-effort MPU6050 wake-up.
- [x] Add TTP223 press-to-talk polling.
- [ ] Register SWEETY board in upstream Kconfig and CMake.
- [ ] Integrate SSD1306 eyes-only renderer (16 expressions).
- [ ] Add MPU6050 motion/tilt expression handling.
- [ ] Compile with supported ESP-IDF toolchain.
- [ ] Hardware-test audio, touch, OLED, sensor and Agent Console registration.

Do not flash until all compile and hardware checks pass.
