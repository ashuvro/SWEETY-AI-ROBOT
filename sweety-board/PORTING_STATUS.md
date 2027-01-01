# SWEETY port status

- [x] Select ESP32-C3 Super Mini V1.5.01 GPIO allocation (physical verification pending).
- [x] Add first Xiaozhi custom-board overlay source.
- [x] Use upstream NoAudioCodecDuplex backend for shared-clock INMP441/MAX98357A I2S (API/build verification pending).
- [x] Add I2C initialization and best-effort MPU6050 wake-up.
- [x] Add TTP223 debounced touch polling that advances the 16-step eye-expression index; touch does not control listening.
- [x] Add standalone 128x64 SSD1306 face renderer with 16 expression modes and final status-icon placement.
- [x] Add SSD1306 I2C transport implementing Xiaozhi Display and connect touch mood changes to the renderer.
- [x] Bundle OLED headers inside the board overlay directory for straightforward copying.
- [x] Add standalone MPU6050 six-axis reader (accelerometer X/Y/Z and gyroscope X/Y/Z).
- [ ] Register SWEETY board in upstream Kconfig and CMake.
- [ ] Connect MPU6050 motion/tilt data to eye-expression selection.
- [x] Connect live Wi-Fi RSSI to the three-bar OLED indicator (1-second polling; RSSI-based 0–3 filled bars).\n- [ ] Connect live battery state to the OLED status indicator.
- [ ] Confirm audio full-duplex implementation against the current upstream ESP-IDF API.
- [ ] Compile with the upstream supported ESP-IDF toolchain.
- [ ] Hardware-test audio, touch, OLED, sensor and Agent Console registration.

The OLED and touch mood path is now integrated in the board source, but the
firmware has not been compiled or hardware-tested. Do not flash until upstream
registration and build checks pass.
