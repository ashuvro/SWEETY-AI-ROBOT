# SWEETY Hardware and Wiring

## Parts list
| Part | Purpose | Status |
|---|---|---|
| ESP32-C3 Super Mini | Main controller and Wi-Fi | Selected |
| 0.96-inch SSD1306 OLED | Animated eyes and status icons | Selected |
| INMP441 | I2S microphone | Selected |
| MAX98357A / MAX98357 I2S | Speaker amplifier | Selected |
| 4-ohm speaker | Voice and audio output | Available |
| TTP223 | Touch input | Selected |
| Micro SD module | MP3/audio storage | Available |

## Current OLED / touch test wiring
| Module pin | ESP32-C3 |
|---|---|
| OLED SDA | GPIO 0 |
| OLED SCL | GPIO 3 |
| OLED VCC | Confirm module voltage requirement |
| OLED GND | GND |
| TTP223 OUT | GPIO 20 |
| TTP223 VCC | 3.3V (verify module marking) |
| TTP223 GND | GND |

## To be confirmed before wiring
- Exact INMP441 BCLK, WS/LRCLK and SD GPIOs
- Exact MAX98357A BCLK, LRC and DIN GPIOs
- SD module SPI CS, SCK, MOSI and MISO GPIOs
- Battery voltage divider and calibrated ADC measurement
- Power supply, charging and protection circuit
- Pin conflicts and boot-strapping restrictions on the exact ESP32-C3 board

Do not assume that microphone and amplifier I2S pins can be assigned independently without checking the firmware's shared I2S configuration and board pin availability.

## Electrical safety
- Confirm module logic voltage before connecting.
- Connect all module grounds to a common ground.
- Do not connect a speaker directly to an ESP32 GPIO.
- Do not connect a Li-ion cell directly to a 3.3 V pin.
- Verify charging and protection circuitry before battery use.
