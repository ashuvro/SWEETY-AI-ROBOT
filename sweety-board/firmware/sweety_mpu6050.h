#pragma once
#include <stdint.h>
#include <math.h>
#include <driver/i2c_master.h>
#include <esp_err.h>

// MPU6050 six-axis burst reader. Values are raw counts and SI-scaled units.
struct SweetyMotion {
    int16_t ax_raw=0, ay_raw=0, az_raw=0, gx_raw=0, gy_raw=0, gz_raw=0;
    float ax_g=0, ay_g=0, az_g=0;
    float gx_dps=0, gy_dps=0, gz_dps=0;
};

class SweetyMpu6050 {
public:
    explicit SweetyMpu6050(i2c_master_dev_handle_t dev): dev_(dev) {}
    esp_err_t begin() {
        const uint8_t wake[2]={0x6B,0x00};
        esp_err_t e=i2c_master_transmit(dev_,wake,sizeof(wake),100);
        if(e!=ESP_OK) return e;
        const uint8_t accel[2]={0x1C,0x00}; // +/-2g
        e=i2c_master_transmit(dev_,accel,sizeof(accel),100);
        if(e!=ESP_OK) return e;
        const uint8_t gyro[2]={0x1B,0x00}; // +/-250 dps
        return i2c_master_transmit(dev_,gyro,sizeof(gyro),100);
    }
    esp_err_t read(SweetyMotion& m) {
        uint8_t reg=0x3B, b[14]{};
        esp_err_t e=i2c_master_transmit_receive(dev_,&reg,1,b,sizeof(b),100);
        if(e!=ESP_OK) return e;
        m.ax_raw=s16(b[0],b[1]); m.ay_raw=s16(b[2],b[3]); m.az_raw=s16(b[4],b[5]);
        m.gx_raw=s16(b[8],b[9]); m.gy_raw=s16(b[10],b[11]); m.gz_raw=s16(b[12],b[13]);
        m.ax_g=m.ax_raw/16384.0f; m.ay_g=m.ay_raw/16384.0f; m.az_g=m.az_raw/16384.0f;
        m.gx_dps=m.gx_raw/131.0f; m.gy_dps=m.gy_raw/131.0f; m.gz_dps=m.gz_raw/131.0f;
        return ESP_OK;
    }
private:
    i2c_master_dev_handle_t dev_;
    static int16_t s16(uint8_t hi,uint8_t lo) { return (int16_t)((uint16_t(hi)<<8)|lo); }
};
