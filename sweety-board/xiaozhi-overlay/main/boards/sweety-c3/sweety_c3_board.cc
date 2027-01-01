#include "wifi_board.h"
#include "display/display.h"
#include "codecs/no_audio_codec.h"
#include "application.h"
#include "config.h"
#include "sweety_oled_display.h"
#include <wifi_manager.h>

#include <driver/gpio.h>
#include <driver/i2c_master.h>
#include <esp_log.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>

#define TAG "SWEETY-C3"

class SweetyC3Board : public WifiBoard {
private:
    i2c_master_bus_handle_t i2c_bus_ = nullptr;
    i2c_master_dev_handle_t mpu6050_ = nullptr;
    volatile uint8_t touch_expression_ = 0;
    SweetyOledDisplay* oled_display_ = nullptr;

    void InitializeI2c() {
        i2c_master_bus_config_t cfg = {};
        cfg.i2c_port = I2C_NUM_0;
        cfg.sda_io_num = SWEETY_I2C_SDA;
        cfg.scl_io_num = SWEETY_I2C_SCL;
        cfg.clk_source = I2C_CLK_SRC_DEFAULT;
        cfg.glitch_ignore_cnt = 7;
        cfg.flags.enable_internal_pullup = 1;
        ESP_ERROR_CHECK(i2c_new_master_bus(&cfg, &i2c_bus_));

        i2c_device_config_t dev_cfg = {};
        dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        dev_cfg.device_address = SWEETY_MPU6050_I2C_ADDRESS;
        dev_cfg.scl_speed_hz = 400000;
        esp_err_t err = i2c_master_bus_add_device(i2c_bus_, &dev_cfg, &mpu6050_);
        if (err == ESP_OK) {
            // Wake MPU6050 from sleep; sample rate and filters can be tuned later.
            const uint8_t wake[] = {0x6B, 0x00};
            err = i2c_master_transmit(mpu6050_, wake, sizeof(wake), 100);
        }
        if (err != ESP_OK) {
            ESP_LOGW(TAG, "MPU6050 not detected; continuing without motion sensor");
            if (mpu6050_) {
                i2c_master_bus_rm_device(mpu6050_);
                mpu6050_ = nullptr;
            }
        }
    }

    void InitializeWifiSignalMonitor() {
        xTaskCreate([](void* arg) {
            auto* self = static_cast<SweetyC3Board*>(arg);
            auto& wifi = WifiManager::GetInstance();
            while (true) {
                if (self->oled_display_) {
                    const bool connected = wifi.IsConnected();
                    const int rssi = connected ? wifi.GetRssi() : -127;
                    self->oled_display_->SetWifiRssi(connected, rssi);
                }
                vTaskDelay(pdMS_TO_TICKS(1000));
            }
        }, "sweety_wifi_rssi", 3072, this, 2, nullptr);
    }

    void InitializeTouch() {
        gpio_config_t cfg = {};
        cfg.pin_bit_mask = 1ULL << SWEETY_TOUCH_GPIO;
        cfg.mode = GPIO_MODE_INPUT;
        cfg.pull_up_en = GPIO_PULLUP_DISABLE;
        cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
        cfg.intr_type = GPIO_INTR_DISABLE;
        ESP_ERROR_CHECK(gpio_config(&cfg));

        // TTP223 is active-high. A debounced press advances the eye mood.
        // It deliberately does NOT start or stop Xiaozhi listening.
        xTaskCreate([](void* arg) {
            auto* self = static_cast<SweetyC3Board*>(arg);
            bool previous = false;
            TickType_t last_change = xTaskGetTickCount();
            while (true) {
                const bool touched = gpio_get_level(SWEETY_TOUCH_GPIO) != 0;
                const TickType_t now = xTaskGetTickCount();
                if (touched != previous && (now - last_change) >= pdMS_TO_TICKS(45)) {
                    previous = touched;
                    last_change = now;
                    if (touched) {
                        self->touch_expression_ = (self->touch_expression_ + 1) % 16;
                        if (self->oled_display_) {
                            self->oled_display_->SetExpression(self->touch_expression_);
                        }
                        ESP_LOGI(TAG, "Touch mood advanced to %u",
                                 static_cast<unsigned>(self->touch_expression_));
                    }
                }
                vTaskDelay(pdMS_TO_TICKS(20));
            }
        }, "sweety_touch", 3072, this, 3, nullptr);
    }

public:

    SweetyC3Board() {
        InitializeI2c();
        InitializeTouch();
        InitializeWifiSignalMonitor();
    }

    AudioCodec* GetAudioCodec() override {
        // ESP32-C3 has one I2S controller. Use one full-duplex channel pair
        // with common BCLK/WS rather than separate simplex I2S controllers.
        static NoAudioCodecDuplex codec(
            AUDIO_INPUT_SAMPLE_RATE, AUDIO_OUTPUT_SAMPLE_RATE,
            SWEETY_I2S_BCLK, SWEETY_I2S_WS, SWEETY_I2S_DOUT, SWEETY_I2S_DIN);
        return &codec;
    }

    Display* GetDisplay() override {
        if (!i2c_bus_) {
            static NoDisplay fallback;
            return &fallback;
        }
        if (!oled_display_) {
            oled_display_ = new SweetyOledDisplay(i2c_bus_);
            oled_display_->SetExpression(touch_expression_);
        }
        return oled_display_;
    }
};

DECLARE_BOARD(SweetyC3Board);
