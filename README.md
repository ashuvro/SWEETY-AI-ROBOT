# SWEETY AI Robot

**SWEETY** is a Bangla-speaking desktop AI companion built around the ESP32-C3 Super Mini, with an Android phone and Wi-Fi-connected AI services handling heavier speech and AI workloads.

## Project goals
- Bangla voice interaction
- Gemini-powered AI responses through a secure backend
- Speech-to-text and sweet female Bangla text-to-speech
- Animated OLED eyes (16 expressions); no text on the face display
- Touch interaction using TTP223
- Microphone input using INMP441
- Speaker output using MAX98357A / MAX98357 I2S amplifier
- SD-card MP3 playback and Bangla radio
- Clock, Wi-Fi status and battery indication
- Android-based control and ESP32 OTA firmware updates

## Hardware
- ESP32-C3 Super Mini
- INMP441 I2S microphone
- MAX98357A I2S amplifier and 4-ohm speaker
- 0.96-inch SSD1306 OLED
- TTP223 touch sensor
- Micro SD module

## Confirmed display wiring
| OLED signal | ESP32-C3 GPIO |
|---|---:|
| SDA | GPIO 20 |
| SCL | GPIO 21 |

Other peripheral GPIO assignments must be finalized against the exact board/module wiring before connecting power.

## Repository layout
- `firmware/esp32-c3/` — ESP32-C3 firmware
- `android/` — Android companion/control app notes and source
- `backend/` — secure AI and speech service
- `docs/` — wiring, architecture and build documentation

## Security
**Never commit API keys, Wi-Fi passwords, tokens, private certificates or personal data.** Keep secrets in local configuration or server environment variables. The Gemini API key must stay on the backend, not in ESP32 firmware or the Android app.

## Development status
Project repository initialized. Hardware pin map, firmware modules, backend and Android app are being developed and tested in stages. Do not treat untested example code as production-ready.

## Language
Project notes may be written in Bangla and English. The robot's primary interaction language is Bangla.
