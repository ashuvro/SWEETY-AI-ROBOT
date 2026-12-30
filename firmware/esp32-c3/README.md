# ESP32-C3 Firmware

Target board: ESP32-C3 Super Mini (USB Type-C).

## Current files
- `SWEETY.ino` — SSD1306 eye test with 16 modes and TTP223 touch.
- `Eyes.h` — 16 expressions with gaze/blink animation.

## GPIO assignment (user's wiring diagram)
| Device / signal | ESP32-C3 GPIO |
|---|---:|
| OLED + MPU6050 SDA | GPIO 0 |
| OLED + MPU6050 SCL | GPIO 3 |
| Battery voltage sense | GPIO 4 |
| MAX98357A BCLK | GPIO 7 |
| MAX98357A LRC | GPIO 5 |
| MAX98357A DIN | GPIO 6 |
| MAX98357A SD/EN | GPIO 10 |
| INMP441 SCK/BCLK | GPIO 2 |
| INMP441 WS/LRCLK | GPIO 1 |
| INMP441 SD/DOUT | GPIO 8 |
| TTP223 OUT | GPIO 20 |
| Future servo signal | GPIO 21 |

MPU6050: VCC=3.3V, GND=GND, AD0=GND (I2C address 0x68). Connect its SDA/SCL in parallel with the OLED SDA/SCL on the same I2C bus.

**Important checks before connecting everything:** GPIO20/21 are commonly the ESP32-C3 UART0 RX/TX pins and may affect serial programming/debugging depending on the exact Super Mini revision. GPIO4 battery sensing requires a correctly calculated resistor divider and ADC calibration; never connect a Li-ion battery directly to GPIO4. The microphone and amplifier are currently assigned separate I2S clock pins; confirm the ESP32-C3 I2S driver supports the intended full-duplex arrangement before wiring both modules. Servo needs a suitable external power supply with common GND; do not power it from an ESP32 GPIO.

## Build prerequisites
- Arduino IDE 2.x
- ESP32 Arduino core with ESP32-C3 support
- U8g2 library

Select the exact ESP32-C3 board profile. Open `SWEETY.ino`; keep `Eyes.h` in the same folder.

## Test behavior
A touch press advances one mode, cycling 1–16. The display refreshes at about 25 FPS. Wi-Fi and battery values are placeholders (0 bars, 100%) in this display-only test.

## Status
Starter code only; not yet compiled or hardware-tested. Audio, battery ADC, MPU6050 motion response, Wi-Fi, SD playback and OTA are not yet implemented.
