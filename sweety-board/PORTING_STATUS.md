# SWEETY porting checklist

- [x] Clear legacy repository files while preserving repository identity/history.
- [x] Record official upstream source and approved GPIO map.
- [ ] Import/pin the upstream source revision.
- [ ] Add unique ESP32-C3 Custom Board implementation under upstream main/boards.
- [ ] Implement INMP441 + MAX98357A I2S audio adapter.
- [ ] Integrate SSD1306 OLED and 16 SWEETY eye expressions (eyes only).
- [ ] Add TTP223 touch expression switching.
- [ ] Add MPU6050 tilt/motion events.
- [ ] Validate GPIO8 boot behavior.
- [ ] Build with supported ESP-IDF and run physical tests.
- [ ] Verify xiaozhi.me device binding and Agent Console behavior.

The upstream Xmini-C3 board is not pin-compatible: it uses an ES8311 codec and different GPIOs. Do not use its prebuilt firmware for SWEETY.
