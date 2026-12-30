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

## Confirmed wiring
| OLED | ESP32-C3 |
|---|---|
| SDA | GPIO 20 |
| SCL | GPIO 21 |
| VCC | Confirm module voltage requirement |
| GND | GND |

## To be confirmed before wiring
- Exact INMP441: BCLK, WS/LRCLK and SD GPIOs
- Exact MAX98357A: BCLK, LRC and DIN GPIOs
- TTP223 OUT GPIO
- SD module SPI: CS, SCK, MOSI and MISO GPIOs
- Power supply, charging circuit and battery-voltage measurement
- Pin conflicts and boot-strapping restrictions on the exact ESP32-C3 board

Do not assume that microphone and amplifier I2S pins can be assigned independently without checking the firmware's shared I2S configuration and board pin availability.

## Electrical safety
- Confirm module logic voltage before connecting.
- Connect all module grounds to a common ground.
- Do not connect a speaker directly to an ESP32 GPIO.
- Do not connect a Li-ion cell directly to a 3.3 V pin.
- Verify charging and protection circuitry before battery use.
