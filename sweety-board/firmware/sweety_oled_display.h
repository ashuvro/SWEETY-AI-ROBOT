#pragma once

#include "display/display.h"
#include "sweety_oled_face.h"
#include <driver/i2c_master.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <esp_log.h>
#include <cstring>
#include <mutex>

class SweetyOledDisplay final : public Display {
public:
    explicit SweetyOledDisplay(i2c_master_bus_handle_t bus) {
        width_ = 128;
        height_ = 64;
        i2c_device_config_t cfg = {};
        cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        cfg.device_address = 0x3C;
        cfg.scl_speed_hz = 400000;
        if (i2c_master_bus_add_device(bus, &cfg, &device_) != ESP_OK) {
            ESP_LOGE("SWEETY-OLED", "Cannot add SSD1306 to I2C bus");
            return;
        }
        const uint8_t init[] = {
            0x00, 0xAE, 0xD5, 0x80, 0xA8, 0x3F, 0xD3, 0x00,
            0x40, 0x8D, 0x14, 0x20, 0x02, 0xA1, 0xC8, 0xDA,
            0x12, 0x81, 0x7F, 0xD9, 0xF1, 0xDB, 0x40, 0xA4,
            0xA6, 0xAF
        };
        if (i2c_master_transmit(device_, init, sizeof(init), 100) != ESP_OK) {
            ESP_LOGE("SWEETY-OLED", "SSD1306 initialization failed");
            return;
        }
        ready_ = true;
        xTaskCreate([](void* arg) {
            auto* self = static_cast<SweetyOledDisplay*>(arg);
            uint32_t frame = 0;
            while (true) {
                {
                    std::lock_guard<std::mutex> guard(self->mutex_);
                    self->face_.render(frame++);
                    self->Flush();
                }
                vTaskDelay(pdMS_TO_TICKS(80));
            }
        }, "sweety_oled", 3072, this, 2, nullptr);
    }

    void SetExpression(uint8_t expression) {
        std::lock_guard<std::mutex> guard(mutex_);
        face_.setExpression(expression);
    }

    bool SetEmotion(const char* emotion) override {
        if (!emotion) return false;
        struct Entry { const char* name; uint8_t id; };
        static const Entry entries[] = {
            {"neutral",0},{"happy",1},{"sad",2},{"angry",3},
            {"surprised",4},{"sleepy",5},{"love",6},{"curious",7},
            {"wink_left",8},{"wink_right",9},{"focused",10},{"worried",11},
            {"excited",12},{"tired",13},{"shy",14},{"listening",15}
        };
        for (const auto& e : entries) {
            if (std::strcmp(emotion, e.name) == 0) {
                SetExpression(e.id);
                return true;
            }
        }
        return false;
    }

    void SetWifiRssi(bool connected, int rssi_dbm) {
        std::lock_guard<std::mutex> guard(mutex_);
        face_.setWifiRssi(connected, rssi_dbm);
    }
    void SetBatteryPercent(uint8_t percent) {
        std::lock_guard<std::mutex> guard(mutex_);
        face_.setBatteryPercent(percent);
    }

private:
    i2c_master_dev_handle_t device_ = nullptr;
    SweetyOledFace face_;
    std::mutex mutex_;
    bool ready_ = false;

    bool Lock(int timeout_ms = 0) override {
        (void)timeout_ms;
        return true;
    }
    void Unlock() override {}

    void Flush() {
        if (!ready_ || !device_) return;
        uint8_t packet[129];
        packet[0] = 0x40;
        std::memcpy(packet + 1, face_.buffer(), SweetyOledFace::BUFFER_SIZE);
        // The framebuffer is page-major, so explicitly select each SSD1306 page.
        for (int page = 0; page < 8; ++page) {
            const uint8_t address[] = {
                0x00, static_cast<uint8_t>(0xB0 | page), 0x00, 0x10
            };
            if (i2c_master_transmit(device_, address, sizeof(address), 100) != ESP_OK) return;
            packet[0] = 0x40;
            std::memcpy(packet + 1, face_.buffer() + page * 128, 128);
            if (i2c_master_transmit(device_, packet, sizeof(packet), 100) != ESP_OK) return;
        }
    }
};
