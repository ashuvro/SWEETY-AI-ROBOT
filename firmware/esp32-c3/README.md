# ESP32-C3 Firmware

Target board: ESP32-C3 Super Mini (USB Type-C).

## Planned firmware modules
1. Wi-Fi connection and reconnect handling
2. Secure communication with the SWEETY backend
3. OLED eye animation engine (16 expressions, U8g2)
4. TTP223 touch event handling
5. I2S microphone capture (INMP441)
6. I2S speaker playback (MAX98357A)
7. SD-card MP3 playback
8. OTA update service
9. Clock, Wi-Fi bars and battery indicator

## Display configuration
- Driver/library: U8g2
- Display: SSD1306 128x64 (confirm exact panel)
- SDA: GPIO 20
- SCL: GPIO 21
- Face display: eyes only; do not print chat text.

## Build prerequisites
Use Arduino IDE 2.x or a compatible ESP32 Arduino core. Select the exact ESP32-C3 board profile and verify the installed core/library versions before compiling.

## Configuration and secrets
Keep Wi-Fi credentials and backend endpoint configuration in an ignored local secrets header. Do not put Gemini API keys in firmware.

## Status
Scaffold only. Firmware source and validated peripheral pin assignments are not yet committed.
