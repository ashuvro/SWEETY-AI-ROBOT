#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "Eyes.h"

// SWEETY ESP32-C3 Super Mini
// Latest working pin plan from the project notes:
static constexpr uint8_t OLED_SDA_PIN = 0;   // OLED + MPU6050 SDA
static constexpr uint8_t OLED_SCL_PIN = 3;   // OLED + MPU6050 SCL
static constexpr uint8_t BATTERY_ADC_PIN = 4; // Divider output only
static constexpr uint8_t AMP_BCLK_PIN = 7;   // MAX98357A BCLK
static constexpr uint8_t AMP_LRC_PIN  = 5;   // MAX98357A LRC
static constexpr uint8_t AMP_DIN_PIN  = 6;   // MAX98357A DIN
static constexpr uint8_t AMP_SD_PIN   = 10;  // MAX98357A SD/EN
static constexpr uint8_t MIC_SCK_PIN  = 2;   // INMP441 SCK/BCLK
static constexpr uint8_t MIC_WS_PIN   = 1;   // INMP441 WS/LRCLK
static constexpr uint8_t MIC_SD_PIN   = 8;   // INMP441 SD/DOUT
static constexpr uint8_t TOUCH_PIN    = 20;  // TTP223 OUT
static constexpr uint8_t SERVO_PIN    = 21;  // Future servo signal; not used in this test

// MPU6050 shares OLED I2C: AD0=GND gives address 0x68.
// Audio pin constants are reserved for later I2S integration; this sketch does not start audio.

// Full-frame buffer for SSD1306 128x64.
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(
  U8G2_R0,
  U8X8_PIN_NONE
);
SweetyEyes eyes(u8g2);

uint8_t eyeMode = 1;
bool lastTouch = false;
uint32_t lastTouchChange = 0;
uint32_t lastFrame = 0;

void setup() {
  Serial.begin(115200);
  delay(150);

  pinMode(TOUCH_PIN, INPUT);

  // Set the I2C pins before starting the OLED.
  Wire.begin(OLED_SDA_PIN, OLED_SCL_PIN);
  Wire.setClock(400000);
  u8g2.begin();

  eyes.setMode(eyeMode);
  Serial.println("SWEETY OLED eye test started");
}

void loop() {
  const uint32_t now = millis();
  const bool touch = (digitalRead(TOUCH_PIN) == HIGH);

  // Debounced touch: one mode change per touch press.
  if (touch != lastTouch && (now - lastTouchChange) >= 35) {
    lastTouchChange = now;
    lastTouch = touch;

    if (touch) {
      eyeMode++;
      if (eyeMode > 16) eyeMode = 1;
      eyes.setMode(eyeMode);
      Serial.print("Eye mode: ");
      Serial.println(eyeMode);
    }
  }

  // Refresh at ~25 FPS; animation itself uses millis().
  if (now - lastFrame >= 40) {
    lastFrame = now;
    // Wi-Fi bars = 0 and battery = 100 for this display-only test.
    // Live Wi-Fi and battery values will be connected in later firmware.
    eyes.draw(0, 100);
  }
}
