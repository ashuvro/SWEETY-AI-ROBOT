#pragma once
#include <driver/gpio.h>

// SWEETY ESP32-C3 Super Mini — revised mapping.
// GPIO2, GPIO8 and GPIO9 are kept free (strapping pins).
// GPIO18/19 reserved for native USB; GPIO20/21 reserved for UART.

// Shared I2S clocks: INMP441 + MAX98357A.
#define SWEETY_I2S_BCLK       GPIO_NUM_0
#define SWEETY_I2S_WS         GPIO_NUM_1
#define SWEETY_I2S_SPK_DOUT   GPIO_NUM_3  // ESP32 -> MAX98357A DIN
#define SWEETY_I2S_MIC_DIN    GPIO_NUM_4  // INMP441 SD -> ESP32

// Shared I2C: SSD1306 OLED + MPU6050.
#define SWEETY_I2C_SDA        GPIO_NUM_5
#define SWEETY_I2C_SCL        GPIO_NUM_6
#define SWEETY_TTP223_OUT     GPIO_NUM_7
#define SWEETY_MPU6050_INT    GPIO_NUM_10 // Optional

#define SWEETY_OLED_ADDR      0x3C
#define SWEETY_MPU6050_ADDR   0x68
