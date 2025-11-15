#pragma once
#include <Wire.h>
#include <math.h>

class CompassSensor {
public:
    CompassSensor(uint8_t sda, uint8_t scl, uint8_t address = 0x0D);
    void begin();
    bool read();
    float getHeadingDeg() const;
    float getHeadingRad() const;
    const char* getCardinalDirection() const;

private:
    void writeReg(uint8_t reg, uint8_t val);
    void initChip();

    uint8_t _sda;
    uint8_t _scl;
    uint8_t _address;

    int16_t _x, _y, _z;
    float _headingDeg, _headingRad;

    // calibration constants
    float _offX = -1042.50;
    float _offY = -141.00;
    float _offZ = -1695.00;
    float _scaleX = 0.75;
    float _scaleY = 0.76;
    float _scaleZ = 2.90;
    float _headingOffset = 30.0; // alignment correction in degrees
};
