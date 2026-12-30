#pragma once
#include <Arduino.h>
#include <U8g2lib.h>
#include <math.h>

// SWEETY OLED face engine: 16 expressions + subtle gaze/blink animation.
// This module does not select I2C pins; initialize U8G2 in the main sketch.
class SweetyEyes {
public:
  explicit SweetyEyes(U8G2 &display) : u8g2(display) {}

  void setMode(uint8_t mode) {
    if (mode >= 1 && mode <= 16) currentMode = mode;
  }

  uint8_t getMode() const { return currentMode; }

  // Motion offsets from MPU6050, clamped to -4..+4 pixels.
  void setMotion(int8_t x, int8_t y) {
    motionX = constrain(x, -4, 4);
    motionY = constrain(y, -4, 4);
  }

  // wifiBars: 0..3. batteryPercent: 0..100.
  void draw(uint8_t wifiBars = 0, uint8_t batteryPercent = 100) {
    const uint32_t now = millis();
    const bool blink = isBlinking(now);
    const int gx = motionX + (int)(1.0f * sinf(now / 1700.0f));
    const int gy = motionY + (int)(1.0f * sinf(now / 2300.0f));

    u8g2.clearBuffer();
    switch (currentMode) {
      case 1:  normal(gx, gy, blink); break;
      case 2:  happy(gx, gy, blink); break;
      case 3:  sleepy(blink); break;
      case 4:  surprised(gx, gy, blink); break;
      case 5:  angry(gx, gy, blink); break;
      case 6:  sad(gx, gy, blink); break;
      case 7:  wink(gx, gy, blink); break;
      case 8:  shy(gx, gy, blink); break;
      case 9:  love(blink); break;
      case 10: curious(gx, gy, blink); break;
      case 11: bashful(blink); break;
      case 12: laugh(blink); break;
      case 13: suspicious(gx, gy, blink); break;
      case 14: calm(blink); break;
      case 15: excited(gx, gy, blink); break;
      case 16: relaxed(blink); break;
      default: normal(gx, gy, blink); break;
    }
    drawBattery(batteryPercent);
    drawWifi(wifiBars);
    u8g2.sendBuffer();
  }

private:
  U8G2 &u8g2;
  uint8_t currentMode = 1;
  int8_t motionX = 0;
  int8_t motionY = 0;

  bool isBlinking(uint32_t now) const {
    // Brief natural blink approximately every 3.8 seconds.
    const uint16_t phase = now % 3800UL;
    return phase >= 90 && phase <= 190;
  }

  void eyeBox(int x, int y, int w, int h, int gx, int gy, bool blink) {
    if (blink) {
      u8g2.drawRBox(x, y + h / 2 - 1, w, 3, 1);
      return;
    }
    u8g2.drawRFrame(x, y, w, h, 4);
    u8g2.drawRBox(x + 6 + gx, y + 5 + gy, w - 12, h - 10, 2);
  }

  void eyeRound(int x, int y, int r, int gx, int gy, bool blink) {
    if (blink) {
      u8g2.drawRBox(x - r, y - 1, 2 * r, 3, 1);
      return;
    }
    u8g2.drawCircle(x, y, r, U8G2_DRAW_ALL);
    u8g2.drawDisc(x + gx, y + gy, max(2, r / 3), U8G2_DRAW_ALL);
  }

  void arch(int x, int y, int w, int h) {
    u8g2.drawLine(x, y + h, x + 2, y + 3);
    u8g2.drawLine(x + 2, y + 3, x + w / 2, y);
    u8g2.drawLine(x + w / 2, y, x + w - 2, y + 3);
    u8g2.drawLine(x + w - 2, y + 3, x + w, y + h);
  }

  void normal(int gx, int gy, bool b) {
    eyeBox(23, 17, 31, 29, gx, gy, b);
    eyeBox(74, 17, 31, 29, gx, gy, b);
  }

  void happy(int gx, int gy, bool b) {
    if (b) { u8g2.drawLine(24, 33, 51, 33); u8g2.drawLine(77, 33, 104, 33); return; }
    arch(24, 19, 27, 15); arch(77, 19, 27, 15);
    u8g2.drawDisc(38 + gx, 39 + gy, 3, U8G2_DRAW_ALL);
    u8g2.drawDisc(90 + gx, 39 + gy, 3, U8G2_DRAW_ALL);
  }

  void sleepy(bool b) {
    u8g2.drawRBox(22, 29, 31, b ? 3 : 5, 2);
    u8g2.drawRBox(75, 29, 31, b ? 3 : 5, 2);
    u8g2.drawDisc(63, 43, 2, U8G2_DRAW_ALL);
  }

  void surprised(int gx, int gy, bool b) {
    eyeRound(38, 30, 12, gx, gy, b);
    eyeRound(90, 30, 12, gx, gy, b);
    if (!b) { u8g2.drawCircle(63, 46, 4, U8G2_DRAW_ALL); }
  }

  void angry(int gx, int gy, bool b) {
    u8g2.drawLine(22, 15, 52, 23); u8g2.drawLine(76, 23, 106, 15);
    eyeBox(25, 24, 27, 22, gx, gy, b);
    eyeBox(76, 24, 27, 22, gx, gy, b);
  }

  void sad(int gx, int gy, bool b) {
    u8g2.drawLine(22, 17, 51, 24); u8g2.drawLine(77, 24, 106, 17);
    eyeBox(25, 24, 27, 23, gx, gy, b);
    eyeBox(76, 24, 27, 23, gx, gy, b);
    if (!b) u8g2.drawLine(50, 48, 53, 44);
  }

  void wink(int gx, int gy, bool b) {
    eyeBox(23, 17, 31, 29, gx, gy, b);
    if (b) u8g2.drawLine(77, 31, 103, 31);
    else { u8g2.drawLine(77, 30, 103, 30); u8g2.drawLine(80, 34, 100, 34); }
  }

  void shy(int gx, int gy, bool b) {
    arch(24, 24, 27, 12); arch(77, 24, 27, 12);
    if (!b) { u8g2.drawDisc(38 + gx, 39 + gy, 3); u8g2.drawDisc(90 + gx, 39 + gy, 3); }
    u8g2.drawLine(17, 43, 23, 46); u8g2.drawLine(105, 46, 111, 43);
  }

  void heartEye(int x, int y) {
    u8g2.drawDisc(x - 4, y - 3, 5);
    u8g2.drawDisc(x + 4, y - 3, 5);
    u8g2.drawTriangle(x - 9, y - 1, x + 9, y - 1, x, y + 11);
  }

  void love(bool b) {
    if (b) { u8g2.drawLine(24, 32, 52, 32); u8g2.drawLine(76, 32, 104, 32); }
    else { heartEye(38, 28); heartEye(90, 28); }
    u8g2.drawDisc(63, 47, 2);
  }

  void curious(int gx, int gy, bool b) {
    eyeRound(37, 29, 13, gx + 1, gy, b);
    eyeRound(91, 31, 8, gx - 1, gy, b);
    u8g2.drawLine(108, 15, 113, 10); u8g2.drawLine(113, 10, 117, 15);
  }

  void bashful(bool b) {
    u8g2.drawRBox(24, 27, 27, b ? 3 : 13, 6);
    u8g2.drawRBox(77, 27, 27, b ? 3 : 13, 6);
    u8g2.drawLine(29, 23, 46, 23); u8g2.drawLine(82, 23, 99, 23);
    u8g2.drawLine(54, 45, 58, 47); u8g2.drawLine(68, 47, 72, 45);
  }

  void laugh(bool b) {
    u8g2.drawLine(23, 31, 34, 22); u8g2.drawLine(34, 22, 49, 31);
    u8g2.drawLine(77, 31, 88, 22); u8g2.drawLine(88, 22, 103, 31);
    if (!b) { u8g2.drawRBox(49, 39, 28, 9, 3); u8g2.drawLine(55, 43, 71, 43); }
  }

  void suspicious(int gx, int gy, bool b) {
    u8g2.drawLine(23, 21, 51, 21); u8g2.drawLine(77, 17, 105, 17);
    u8g2.drawRFrame(25, 25, 28, 21, 3);
    u8g2.drawRFrame(76, 21, 28, 25, 3);
    if (!b) { u8g2.drawDisc(44 + gx, 35 + gy, 4); u8g2.drawDisc(84 + gx, 34 + gy, 4); }
  }

  void calm(bool b) {
    u8g2.drawRBox(24, 27, 28, b ? 3 : 12, 5);
    u8g2.drawRBox(76, 27, 28, b ? 3 : 12, 5);
    u8g2.drawLine(23, 24, 53, 24); u8g2.drawLine(75, 24, 105, 24);
  }

  void starEye(int cx, int cy) {
    u8g2.drawCircle(cx, cy, 11, U8G2_DRAW_ALL);
    u8g2.drawLine(cx, cy - 8, cx, cy + 8);
    u8g2.drawLine(cx - 8, cy, cx + 8, cy);
    u8g2.drawLine(cx - 6, cy - 6, cx + 6, cy + 6);
    u8g2.drawLine(cx + 6, cy - 6, cx - 6, cy + 6);
  }

  void excited(int gx, int gy, bool b) {
    if (!b) { starEye(38 + gx, 29 + gy); starEye(90 + gx, 29 + gy); }
    else { u8g2.drawLine(25, 30, 51, 30); u8g2.drawLine(77, 30, 103, 30); }
    u8g2.drawLine(109, 15, 115, 15); u8g2.drawLine(112, 12, 112, 18);
  }

  void relaxed(bool b) {
    u8g2.drawRBox(24, 30, 28, b ? 3 : 7, 4);
    u8g2.drawRBox(76, 30, 28, b ? 3 : 7, 4);
    u8g2.drawLine(28, 25, 48, 25); u8g2.drawLine(80, 25, 100, 25);
    u8g2.drawLine(57, 44, 69, 44);
  }

  void drawBattery(uint8_t percent) {
    percent = min((uint8_t)100, percent);
    u8g2.drawFrame(3, 55, 15, 7);
    u8g2.drawBox(18, 57, 2, 3);
    const uint8_t width = (uint16_t)percent * 11 / 100;
    if (width) u8g2.drawBox(5, 57, width, 3);
  }

  void drawWifi(uint8_t bars) {
    if (bars > 3) bars = 3;
    for (uint8_t i = 0; i < 3; ++i) {
      const uint8_t h = 3 + i * 2;
      const uint8_t x = 111 + i * 5;
      if (i < bars) u8g2.drawBox(x, 62 - h, 3, h);
      else u8g2.drawFrame(x, 62 - h, 3, h);
    }
  }
};
