#include <Arduino.h>
#include <Wire.h>
#include <U8g2lib.h>
#include "Eyes.h"

// SWEETY ESP32-C3 Super Mini
// Latest working pin plan from the project notes:
static constexpr uint8_t OLED_SDA_PIN = 0;
static constexpr uint8_t OLED_SCL_PIN = 3;
static constexpr uint8_t TOUCH_PIN    = 20;  // TTP223 OUT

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
