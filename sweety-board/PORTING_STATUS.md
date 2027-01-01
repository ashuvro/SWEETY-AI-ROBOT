# SWEETY hardware allocation and port status

## Final proposed pin allocation
- I2S BCLK: GPIO0 (INMP441 SCK + MAX98357A BCLK)
- I2S WS/LRCLK: GPIO1 (INMP441 WS + MAX98357A LRC)
- Speaker DIN: GPIO3
- Microphone SD: GPIO4
- I2C SDA: GPIO5 (OLED + MPU6050)
- I2C SCL: GPIO6 (OLED + MPU6050)
- TTP223 OUT: GPIO7
- MPU6050 INT: GPIO10 (optional)

GPIO2/8/9 are intentionally unused (strapping pins). GPIO18/19 remain unused for USB.

## Checklist
- [x] Select GPIO allocation for ESP32-C3 Super Mini V1.5.01.
- [x] Document power and pin constraints.
- [ ] Implement Xiaozhi custom-board support.
- [ ] Implement and verify shared-clock I2S microphone/speaker operation.
- [ ] Integrate SSD1306 16-expression eye UI.
- [ ] Integrate TTP223 touch and MPU6050 events.
- [ ] Build and physically test before flashing.
- [ ] Verify xiaozhi.me device binding and Agent Console.
