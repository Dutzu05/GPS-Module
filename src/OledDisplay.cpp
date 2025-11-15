#include "OledDisplay.h"
#include <cstdio>  // for snprintf

OledDisplay::OledDisplay(uint8_t sda, uint8_t scl)
    : _oled(U8G2_R0, scl, sda, U8X8_PIN_NONE) {}

void OledDisplay::begin() {
    _oled.begin();
    _oled.setFont(u8g2_font_6x10_tf);
}


void OledDisplay::showHeading(float deg, float rad, const char* dir) {
    _oled.clearBuffer();
    _oled.drawStr(0, 12, "QMC5883L Heading:");
    char buf[32];
    snprintf(buf, sizeof(buf), "Deg: %.1f", deg);
    _oled.drawStr(0, 28, buf);
    snprintf(buf, sizeof(buf), "Rad: %.2f", rad);
    _oled.drawStr(0, 42, buf);
    snprintf(buf, sizeof(buf), "Dir: %s", dir);
    _oled.drawStr(0, 56, buf);
    _oled.sendBuffer();
}
