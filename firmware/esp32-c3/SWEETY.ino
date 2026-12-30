#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "Eyes.h"

// SWEETY ESP32-C3 Super Mini
// OLED and MPU6050 share the same I2C bus.
static constexpr uint8_t OLED_SDA_PIN = 0;
static constexpr uint8_t OLED_SCL_PIN = 3;
static constexpr uint8_t MPU_ADDR = 0x68;

// Other project GPIOs are reserved; not used in this test.
static constexpr uint8_t BATTERY_ADC_PIN = 4;
static constexpr uint8_t AMP_BCLK_PIN = 7;
static constexpr uint8_t AMP_LRC_PIN = 5;
static constexpr uint8_t AMP_DIN_PIN = 6;
static constexpr uint8_t AMP_SD_PIN = 10;
static constexpr uint8_t MIC_SCK_PIN = 2;
static constexpr uint8_t MIC_WS_PIN = 1;
static constexpr uint8_t MIC_SD_PIN = 8;
static constexpr uint8_t TOUCH_PIN = 20;  // TTP223 not connected in this test
static constexpr uint8_t SERVO_PIN = 21;  // future servo, not used

U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
SweetyEyes eyes(u8g2);

uint32_t lastFrame = 0;
uint32_t lastMpuRead = 0;
uint32_t lastModeChange = 0;
uint8_t testMode = 1;
bool mpuReady = false;
int16_t ax = 0, ay = 0, az = 0;

bool writeMpuRegister(uint8_t reg, uint8_t value) {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(reg);
  Wire.write(value);
  return Wire.endTransmission() == 0;
}

bool readMpuAccel() {
  Wire.beginTransmission(MPU_ADDR);
  Wire.write(0x3B); // ACCEL_XOUT_H
  if (Wire.endTransmission(false) != 0) return false;

  const uint8_t received = Wire.requestFrom((uint8_t)MPU_ADDR, (size_t)6, true);
  if (received != 6) return false;

  ax = (int16_t)((Wire.read() << 8) | Wire.read());
  ay = (int16_t)((Wire.read() << 8) | Wire.read());
  az = (int16_t)((Wire.read() << 8) | Wire.read());
  return true;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  Wire.setClock(100000); // reliable shared I2C speed for OLED + MPU6050

  u8g2.begin();

  // Wake MPU6050: PWR_MGMT_1 register 0x6B, clear sleep bit.
  mpuReady = writeMpuRegister(0x6B, 0x00);
  delay(100);

  Serial.println("SWEETY MPU6050 eye-motion test");
  if (mpuReady && readMpuAccel()) {
    Serial.println("MPU6050 found at 0x68");
  } else {
    mpuReady = false;
    Serial.println("MPU6050 not responding. Check SDA/SCL, power and AD0.");
  }
}

void loop() {
  const uint32_t now = millis();

  // Automatically preview all 16 face expressions, one every 2.5 seconds.
  if (now - lastModeChange >= 2500) {
    lastModeChange = now;
    testMode = (testMode % 16) + 1;
    eyes.setMode(testMode);
    Serial.print("Eye expression mode: ");
    Serial.println(testMode);
  }

  // Read motion at 20 Hz.
  if (now - lastMpuRead >= 50) {
    lastMpuRead = now;

    if (mpuReady && readMpuAccel()) {
      // Convert tilt acceleration into small eye offsets.
      // Signs can be reversed later if the physical direction feels opposite.
      int8_t eyeX = 0;
      int8_t eyeY = 0;

      if (ax > 5000) eyeX = 3;
      else if (ax < -5000) eyeX = -3;

      if (ay > 5000) eyeY = 3;
      else if (ay < -5000) eyeY = -3;

      eyes.setMotion(eyeX, eyeY);
    }
  }

  // Draw at about 25 FPS. Blink and subtle eye motion are handled by Eyes.h.
  if (now - lastFrame >= 40) {
    lastFrame = now;
    eyes.draw(0, 100); // Wi-Fi placeholder: 0 bars; battery placeholder: 100%
  }
}
