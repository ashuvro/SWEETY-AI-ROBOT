# SWEETY firmware modules

This directory keeps the standalone source copies of the OLED face renderer
and MPU6050 six-axis reader. The board overlay also contains the OLED headers
inside `xiaozhi-overlay/main/boards/sweety-c3/` so it can be copied into
the upstream Xiaozhi tree as one complete board directory.

- `sweety_oled_face.h`: 128x64 SSD1306 framebuffer renderer with 16
  expressions, central eyes and small nose, no text/mouth/eyebrows, continuous
  battery fill at bottom-left, and exactly three Wi-Fi bars at bottom-right.
- `sweety_oled_display.h`: SSD1306 I2C transport and Xiaozhi Display
  adapter; the board now instantiates this adapter and routes TTP223 mood
  changes to it.
- `sweety_mpu6050.h`: MPU6050 initialization and six-axis accelerometer/
  gyroscope burst reader. Motion-to-expression integration remains pending.

The port is not yet a flash-ready firmware: upstream Kconfig/CMake registration,
ESP-IDF compilation, and physical verification of the GPIO map and shared I2S
full-duplex path are still required.
