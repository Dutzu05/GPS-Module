#include "CompassSensor.h"

CompassSensor::CompassSensor(uint8_t sda, uint8_t scl, uint8_t address)
    : _sda(sda), _scl(scl), _address(address),
      _x(0), _y(0), _z(0), _headingDeg(0), _headingRad(0) {}

void CompassSensor::begin() {
    Wire.begin(_sda, _scl, 100000);
    initChip();
}

void CompassSensor::writeReg(uint8_t reg, uint8_t val) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.write(val);
    Wire.endTransmission();
}

void CompassSensor::initChip() {
    writeReg(0x0B, 0x01);  // Set/Reset period
    writeReg(0x09, 0x1D);  // Control register
    delay(10);
}

bool CompassSensor::read() {
    Wire.beginTransmission(_address);
    Wire.write(0x00);
    if (Wire.endTransmission(false) != 0) return false;
    if (Wire.requestFrom(_address, (uint8_t)6) != 6) return false;

    uint8_t xl = Wire.read(), xh = Wire.read();
    uint8_t yl = Wire.read(), yh = Wire.read();
    uint8_t zl = Wire.read(), zh = Wire.read();

    _x = (int16_t)((xh << 8) | xl);
    _y = (int16_t)((yh << 8) | yl);
    _z = (int16_t)((zh << 8) | zl);

    float x = (_x - _offX) * _scaleX;
    float y = (_y - _offY) * _scaleY;
    float z = (_z - _offZ) * _scaleZ;

    _headingRad = atan2(y, x);
    _headingDeg = _headingRad * (180.0 / M_PI);
    if (_headingDeg < 0) _headingDeg += 360.0;
    _headingDeg += _headingOffset;
    if (_headingDeg >= 360.0) _headingDeg -= 360.0;

    return true;
}

float CompassSensor::getHeadingDeg() const { return _headingDeg; }
float CompassSensor::getHeadingRad() const { return _headingRad; }

const char* CompassSensor::getCardinalDirection() const {
    static const char* dirs[] = {"N","NE","E","SE","S","SW","W","NW"};
    int idx = int((_headingDeg + 22.5) / 45.0) % 8;
    return dirs[idx];
}
