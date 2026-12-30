# SWEETY AI Robot

Bangla-speaking desktop AI companion using ESP32-C3 Super Mini, Android and a Wi-Fi backend.

## Main features planned
- Bangla voice interaction with Gemini through a secure backend
- Android speech recognition and Bangla TTS
- 16 animated OLED eye expressions, touch and motion response
- INMP441 microphone, MAX98357A speaker, SD MP3/radio
- Wi-Fi control, battery indication and OTA updates

## Current GPIO plan
See [full hardware map](docs/HARDWARE.md). The map follows the wiring table supplied by the project owner. Check board revision, UART pin use, I2S clock compatibility and battery divider before wiring all modules.

## Repository layout
- `firmware/esp32-c3/` — ESP32-C3 firmware
- `android/` — Android companion app
- `backend/` — secure AI/speech backend
- `docs/` — hardware and build notes

## Security
Never commit API keys, Wi-Fi passwords, tokens or personal data. Keep Gemini API keys on the backend only.

## Development status
The OLED eye engine and touch test sketch are starter code and have not yet been compiled or hardware-tested. Audio, MPU6050 motion, battery measurement, Android, backend and OTA remain to be implemented.
