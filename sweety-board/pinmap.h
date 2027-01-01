#pragma once
#include <driver/gpio.h>

// SWEETY — ESP32-C3 Super Mini (V1.5.01)
// Final proposed GPIO allocation. Avoids ESP32-C3 strapping GPIO2/8/9
// and keeps USB D-/D+ GPIO18/19 unused.

// Shared I2S clocks for INMP441 microphone and MAX98357A speaker.
#define SWEETY_I2S_BCLK       GPIO_NUM_0
#define SWEETY_I2S_WS         GPIO_NUM_1
#define SWEETY_I2S_SPK_DIN    GPIO_NUM_3
#define SWEETY_I2S_MIC_SD     GPIO_NUM_4

// Shared I2C bus: SSD1306 OLED + MPU6050.
#define SWEETY_I2C_SDA        GPIO_NUM_5
#define SWEETY_I2C_SCL        GPIO_NUM_6

// User input and optional motion interrupt.
#define SWEETY_TTP223_OUT     GPIO_NUM_7
#define SWEETY_MPU6050_INT    GPIO_NUM_10

#define SWEETY_OLED_ADDR      0x3C
#define SWEETY_MPU6050_ADDR   0x68
