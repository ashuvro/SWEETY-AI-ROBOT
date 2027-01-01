# SWEETY — Xiaozhi AI Robot

Target hardware: ESP32-C3 Super Mini, INMP441 microphone, MAX98357A amplifier/speaker, 0.96-inch SSD1306 OLED, TTP223 touch, MPU6050 IMU.

## Revised GPIO map
| Signal | GPIO |
|---|---:|
| I2S BCLK: MAX98357A BCLK + INMP441 SCK | 0 |
| I2S WS: MAX98357A LRC + INMP441 WS | 1 |
| Speaker data: MAX98357A DIN | 3 |
| Microphone data: INMP441 SD | 4 |
| I2C SDA: OLED + MPU6050 | 5 |
| I2C SCL: OLED + MPU6050 | 6 |
| TTP223 OUT | 7 |
| MPU6050 INT (optional) | 10 |

GPIO2, 8 and 9 are intentionally unused because they are ESP32-C3 strapping pins. GPIO18/19 remain free for native USB; GPIO20/21 remain free for UART/programming. This assumes the common ESP32-C3 Super Mini exposes GPIO0, 1, 3, 4, 5, 6, 7 and 10.

Wiring: INMP441 and MAX98357A share BCLK/WS but use separate data pins. OLED and MPU6050 share I2C (typical addresses 0x3C and 0x68). Tie all grounds together. Power I2C and TTP223 modules at 3.3V; do not apply 5V logic to GPIO. MPU6050 INT is optional. Verify module labels and board variant before wiring.

Official upstream: https://github.com/78/xiaozhi-esp32

Do not flash generic Xmini-C3 firmware: it uses different pins and an ES8311 codec. The custom SWEETY board driver, audio integration, eye renderer, touch/IMU handlers, and verified build are still pending.
