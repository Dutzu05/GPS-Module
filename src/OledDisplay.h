// OledDisplay.h
#pragma once
#include <U8g2lib.h>

class OledDisplay {
public:
    OledDisplay(uint8_t sda, uint8_t scl);
    void begin();
    void showHeading(float deg, float rad, const char* dir);
private:
    U8G2_SSD1306_128X64_NONAME_F_SW_I2C _oled;
};
