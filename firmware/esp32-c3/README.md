# ESP32-C3 Firmware

Target board: ESP32-C3 Super Mini (USB Type-C).

## Current display test files
- `SWEETY.ino` — starts SSD1306 and cycles through 16 eye modes using TTP223.
- `Eyes.h` — 16 expression drawing functions with subtle gaze/blink timing.

## Current test pin map
| Signal | ESP32-C3 GPIO |
|---|---:|
| OLED SDA | GPIO 0 |
| OLED SCL | GPIO 3 |
| TTP223 OUT | GPIO 20 |

Confirm the exact ESP32-C3 Super Mini board pinout before wiring. Do not assume GPIO assignments are safe on every clone/variant.

## Build prerequisites
- Arduino IDE 2.x
- ESP32 Arduino core with ESP32-C3 support
- U8g2 library

Select the exact ESP32-C3 board profile. Open `SWEETY.ino` from this folder; keep `Eyes.h` in the same folder.

## Test behavior
A touch press advances one mode, cycling from 1 to 16 and back to 1. The display refreshes at about 25 FPS. This test shows placeholder values for Wi-Fi (0 bars) and battery (100%); live readings are not connected yet.

## Status
Display-only starter code. Not yet compiled or hardware-tested. Audio, Wi-Fi, battery measurement, SD playback and OTA are not included in this test sketch.
