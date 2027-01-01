# SWEETY porting checklist

- [x] Clear legacy project files while preserving repository identity/history.
- [x] Record official Xiaozhi upstream reference.
- [x] Select revised GPIO map avoiding ESP32-C3 strapping pins 2, 8 and 9.
- [ ] Add unique ESP32-C3 Custom Board implementation under upstream main/boards.
- [ ] Implement INMP441 + MAX98357A full-duplex/shared-clock I2S audio adapter.
- [ ] Integrate SSD1306 OLED and 16 SWEETY eye expressions (eyes only).
- [ ] Add TTP223 touch expression switching.
- [ ] Add MPU6050 tilt/motion events.
- [ ] Build with supported ESP-IDF and run physical tests.
- [ ] Verify xiaozhi.me device binding and Agent Console behavior.

## GPIO
BCLK GPIO0; WS GPIO1; MAX98357A DIN GPIO3; INMP441 SD GPIO4;
OLED+MPU SDA GPIO5; OLED+MPU SCL GPIO6; TTP223 OUT GPIO7;
MPU6050 INT GPIO10 (optional).

GPIO2/8/9 intentionally unused. GPIO18/19 reserved for native USB;
GPIO20/21 reserved for UART/programming. Confirm the exact board variant exposes these pins.
