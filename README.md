# SWEETY — Xiaozhi AI Robot

Custom hardware port for the ESP32-C3 Super Mini (V1.5.01), intended for connection to xiaozhi.me and the Xiaozhi Agent Console.

## Hardware
- ESP32-C3 Super Mini (V1.5.01)
- INMP441 I2S microphone
- MAX98357A I2S amplifier + speaker
- 0.96-inch SSD1306 I2C OLED
- TTP223 capacitive touch sensor
- MPU6050 IMU

## SWEETY GPIO map

| Module | Signal | ESP32-C3 GPIO |
|---|---|---:|
| INMP441 | SCK | 0 |
| MAX98357A | BCLK | 0 |
| INMP441 | WS | 1 |
| MAX98357A | LRC/WS | 1 |
| MAX98357A | DIN | 3 |
| INMP441 | SD | 4 |
| OLED + MPU6050 | SDA | 5 |
| OLED + MPU6050 | SCL | 6 |
| TTP223 | OUT | 7 |
| MPU6050 | INT (optional) | 10 |

Power: connect module grounds together. Use 3.3V for INMP441, OLED, MPU6050 and TTP223. MAX98357A power should follow the breakout board specification; speaker connects only to the amplifier's speaker outputs, never directly to an ESP32 pin.

## Pin-selection notes
GPIO2, GPIO8 and GPIO9 are left unused because they are ESP32-C3 strapping pins. GPIO18/19 are left unused for native USB. GPIO0/1 are shared I2S clocks; the microphone and amplifier must be configured for compatible I2S timing. GPIO4–7 are used as ordinary GPIO after boot; disable JTAG use if it conflicts with this allocation.

## Status
This repository contains the hardware allocation and porting scaffold. A complete Xiaozhi custom-board implementation, tested I2S full-duplex path, OLED eye renderer, touch/IMU integration, and successful build/physical validation are still required before flashing.
