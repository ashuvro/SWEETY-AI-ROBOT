# SWEETY — Xiaozhi AI Robot

SWEETY is being ported to the official [78/xiaozhi-esp32](https://github.com/78/xiaozhi-esp32) firmware for connection to xiaozhi.me and the Agent Console.

## Hardware
- ESP32-C3 Super Mini
- INMP441 microphone
- MAX98357A amplifier + speaker
- 0.96-inch SSD1306 OLED
- TTP223 touch
- MPU6050 (shares I2C with OLED)

## Fixed GPIO map
| Signal | GPIO |
|---|---:|
| MAX98357A BCLK + INMP441 SCK | 2 |
| MAX98357A LRC/WS + INMP441 WS | 1 |
| MAX98357A DIN | 3 |
| INMP441 SD | 8 |
| OLED SDA + MPU6050 SDA | 20 |
| OLED SCL + MPU6050 SCL | 21 |
| TTP223 OUT | 4 |

Use common GND and 3.3V logic. GPIO8 is an ESP32-C3 strapping pin; test boot behavior with the microphone connected.

## Upstream source
The upstream firmware is configured as a Git submodule in `.gitmodules`. Initialize it after cloning:

```sh
git submodule update --init --recursive
```

## Porting status
The old project files have been cleared. The pin map and upstream reference are committed. The custom SWEETY board driver, I2S audio integration, OLED eye renderer, touch/IMU events, and a verified ESP-IDF build are not yet complete. Do not flash generic Xmini-C3 firmware: it uses different pins and an ES8311 codec, not SWEETY's INMP441 + MAX98357A wiring.

Follow upstream's current ESP-IDF requirement (6.0.1+, recommended release/v6.1). Hardware validation is required before claiming the port is complete.
