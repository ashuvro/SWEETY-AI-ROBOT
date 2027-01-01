#pragma once
#include <driver/gpio.h>

// SWEETY ESP32-C3 Super Mini — approved fixed pin map.
#define SWEETY_I2S_BCLK       GPIO_NUM_2
#define SWEETY_I2S_WS         GPIO_NUM_1
#define SWEETY_I2S_SPK_DIN    GPIO_NUM_3
#define SWEETY_I2S_MIC_SD     GPIO_NUM_8

// SSD1306 OLED + MPU6050 share the I2C bus.
#define SWEETY_I2C_SDA        GPIO_NUM_20
#define SWEETY_I2C_SCL        GPIO_NUM_21
#define SWEETY_TTP223_OUT     GPIO_NUM_4

#define SWEETY_OLED_ADDR      0x3C
#define SWEETY_MPU6050_ADDR   0x68
