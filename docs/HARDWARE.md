# SWEETY Hardware and Wiring

## Parts
- ESP32-C3 Super Mini
- SSD1306 128x64 OLED
- MPU6050
- INMP441 I2S microphone
- MAX98357A I2S amplifier and 4-ohm speaker
- TTP223 touch sensor
- Battery and protected charging/power circuit
- Future servo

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

## Electrical safety
- Confirm each module's supply-voltage requirements.
- All modules need a common ground.
- Never connect a speaker directly to an ESP32 GPIO.
- Never connect a Li-ion cell directly to GPIO4 or the 3.3V rail.
- Use a suitable battery divider for ADC sensing and calibrate it.
- Power a servo from a suitable supply, not an ESP32 GPIO/3.3V pin.
