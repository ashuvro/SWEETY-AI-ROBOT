#pragma once
#include <stdint.h>
#include <string.h>
#include <algorithm>

// SWEETY 128x64 SSD1306 monochrome face renderer.
// Produces a 1024-byte page buffer; transport it over the shared I2C bus
// with your SSD1306 driver. No text is drawn.
class SweetyOledFace {
public:
    static constexpr int WIDTH = 128, HEIGHT = 64, BUFFER_SIZE = 1024;
    enum Expression : uint8_t {
        NEUTRAL, HAPPY, SAD, ANGRY, SURPRISED, SLEEPY, LOVE, CURIOUS,
        WINK_LEFT, WINK_RIGHT, FOCUSED, WORRIED, EXCITED, TIRED, SHY, LISTENING
    };

    SweetyOledFace() { clear(); }
    void setExpression(uint8_t e) { expression_ = e % 16; }
    void setBatteryPercent(uint8_t p) { battery_ = p > 100 ? 100 : p; }
    void setWifiRssi(bool connected, int rssi_dbm) {
        if (!connected) { wifi_bars_ = 0; return; }
        // Convert current station RSSI into 0..3 live signal bars.
        wifi_bars_ = (rssi_dbm >= -60) ? 3 :
                     (rssi_dbm >= -70) ? 2 :
                     (rssi_dbm >= -80) ? 1 : 0;
    }
    const uint8_t* buffer() const { return fb_; }

    void render(uint32_t frame = 0) {
        clear();
        const int blink = (frame % 97 < 2) ? 1 : 0;
        int eyeH = 23, eyeW = 27, leftY = 17, rightY = 17;
        bool leftClosed = false, rightClosed = false;
        switch (expression_) {
        case HAPPY: eyeH=17; leftY=22; rightY=22; break;
        case SAD: leftY=20; rightY=20; break;
        case ANGRY: eyeH=19; leftY=18; rightY=18; break;
        case SURPRISED: eyeH=29; eyeW=25; leftY=14; rightY=14; break;
        case SLEEPY: eyeH=10; leftY=27; rightY=27; break;
        case LOVE: eyeH=22; break;
        case CURIOUS: rightY=14; break;
        case WINK_LEFT: leftClosed=true; break;
        case WINK_RIGHT: rightClosed=true; break;
        case FOCUSED: eyeH=15; leftY=23; rightY=23; break;
        case WORRIED: leftY=20; rightY=20; break;
        case EXCITED: eyeH=27; leftY=15; rightY=15; break;
        case TIRED: eyeH=12; leftY=25; rightY=25; break;
        case SHY: eyeH=17; leftY=21; rightY=21; break;
        case LISTENING: eyeH=25; leftY=16; rightY=16; break;
        default: break;
        }
        if (blink) leftClosed = rightClosed = true;
        drawEye(23, leftY, eyeW, eyeH, leftClosed, expression_ == LOVE);
        drawEye(78, rightY, eyeW, eyeH, rightClosed, expression_ == LOVE);
        // Small nose only; no mouth or eyebrows.
        fillRoundRect(60, 43, 8, 4, 2);
        drawBattery();
        drawWifi();
    }

private:
    uint8_t fb_[BUFFER_SIZE]{};
    uint8_t expression_=NEUTRAL, battery_=100;
    uint8_t wifi_bars_=0;

    void clear() { memset(fb_, 0, sizeof(fb_)); }
    void pixel(int x,int y,bool on=true) {
        if(x<0||x>=WIDTH||y<0||y>=HEIGHT) return;
        const int i=x+(y/8)*WIDTH;
        if(on) fb_[i] |= uint8_t(1U<<(y&7)); else fb_[i] &= uint8_t(~(1U<<(y&7)));
    }
    void fillRect(int x,int y,int w,int h) {
        for(int yy=y;yy<y+h;yy++) for(int xx=x;xx<x+w;xx++) pixel(xx,yy);
    }
    void fillRoundRect(int x,int y,int w,int h,int r) {
        for(int yy=0;yy<h;yy++) for(int xx=0;xx<w;xx++) {
            int dx=xx<r?r-xx-1:(xx>=w-r?xx-(w-r):0);
            int dy=yy<r?r-yy-1:(yy>=h-r?yy-(h-r):0);
            if(dx==0||dy==0||dx*dx+dy*dy<=r*r) pixel(x+xx,y+yy);
        }
    }
    void drawEye(int x,int y,int w,int h,bool closed,bool heart) {
        if(closed) { fillRect(x+3,y+h/2,w-6,2); return; }
        fillRoundRect(x,y,w,h,5);
        // Dark pupil cut-out and a small highlight create the pixel-eye look.
        for(int yy=y+4;yy<y+h-4;yy++)
            for(int xx=x+6;xx<x+w-6;xx++) pixel(xx,yy,false);
        fillRect(x+w/2-2,y+7,5,5);
        if(heart) { pixel(x+w/2-5,y+15); pixel(x+w/2+5,y+15); }
    }
    void drawBattery() {
        // Bottom-left: continuous fill, deliberately no internal segments.
        for(int x=3;x<29;x++) { pixel(x,53); pixel(x,62); }
        for(int y=53;y<=62;y++) { pixel(3,y); pixel(28,y); }
        for(int y=56;y<=59;y++) pixel(30,y);
        int width=(24* battery_)/100;
        if(width) fillRect(5,55,width,6);
    }
    void drawWifi() {
        // Bottom-right: always exactly three ascending bars; fill reflects live RSSI.
        const int x=105, base=62;
        const int heights[3] = {5, 8, 12};
        for (int i=0; i<3; ++i) {
            const int left = x + i*7;
            for (int yy=0; yy<heights[i]; ++yy) {
                for (int xx=0; xx<5; ++xx) {
                    const bool lit = (i < wifi_bars_) && (yy < heights[i]);
                    if (lit) pixel(left+xx, base-yy);
                    else {
                        // Outline the inactive bar without changing the three-bar icon shape.
                        if (xx==0 || xx==4 || yy==0 || yy==heights[i]-1)
                            pixel(left+xx, base-yy);
                    }
                }
            }
        }
    }
};
