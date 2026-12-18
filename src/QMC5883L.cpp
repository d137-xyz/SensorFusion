#include "QMC5883L.h"

QMC5883L::QMC5883L(uint8_t addr) : _address(addr) {}

bool QMC5883L::begin() {
    Wire.begin();
    writeRegister(0x0B, 0x01); // Reset
    writeRegister(0x09, 0x1D); // Config: 200Hz, Full Scale Range ±8G
    return true;
}

void QMC5883L::sleep() {
    writeRegister(0x09, 0x00);
}

void QMC5883L::calibrate() {
    float x, y, z;
    float minX = 32767, minY = 32767, minZ = 32767;
    float maxX = -32768, maxY = -32768, maxZ = -32768;

    // Collect data in all orientations
    for (int i = 0; i < 500; i++) {
        getHeading(x, y, z);

        if (x == 0 && y == 0 && z == 0) continue; // Ignore invalid readings

        if (x < minX) minX = x;
        if (y < minY) minY = y;
        if (z < minZ) minZ = z;

        if (x > maxX) maxX = x;
        if (y > maxY) maxY = y;
        if (z > maxZ) maxZ = z;

        delay(10); // Small delay between readings
    }

    // Calculate offsets
    _offsetX = (maxX + minX) / 2.0;
    _offsetY = (maxY + minY) / 2.0;
    _offsetZ = (maxZ + minZ) / 2.0;

    // Calculate scaling factors
    /*
    _scaleX = 2.0 / (maxX - minX);
    _scaleY = 2.0 / (maxY - minY);
    _scaleZ = 2.0 / (maxZ - minZ);
    */

    _scaleX = (maxX - minX) == 0 ? 1.0 : 2.0 / (maxX - minX);
    _scaleY = (maxY - minY) == 0 ? 1.0 : 2.0 / (maxY - minY);
    _scaleZ = (maxZ - minZ) == 0 ? 1.0 : 2.0 / (maxZ - minZ);
}

void QMC5883L::getCalibration(float &offsetX, float &offsetY, float &offsetZ, float &scaleX, float &scaleY, float &scaleZ) {
    offsetX = _offsetX;
    offsetY = _offsetY;
    offsetZ = _offsetZ;
    scaleX = _scaleX;
    scaleY = _scaleY;
    scaleZ = _scaleZ;
}

void QMC5883L::setCalibration(float offsetX, float offsetY, float offsetZ, float scaleX, float scaleY, float scaleZ) {
    _offsetX = offsetX;
    _offsetY = offsetY;
    _offsetZ = offsetZ;
    _scaleX = scaleX;
    _scaleY = scaleY;
    _scaleZ = scaleZ;
}

void QMC5883L::getHeading(float &x, float &y, float &z) {
    uint8_t buffer[6];
    readRegisters(0x00, 6, buffer);

    int16_t rawX = (int16_t)((buffer[1] << 8) | buffer[0]);
    int16_t rawY = (int16_t)((buffer[3] << 8) | buffer[2]);
    int16_t rawZ = (int16_t)((buffer[5] << 8) | buffer[4]);

/*
    float scale = 1.0 / 1200.0; // Scale factor based on range
    x = rawX * scale;
    y = rawY * scale;
    z = rawZ * scale;
*/

    x = (rawX - _offsetX) * _scaleX;
    y = (rawY - _offsetY) * _scaleY;
    z = (rawZ - _offsetZ) * _scaleZ;
}

void QMC5883L::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void QMC5883L::readRegisters(uint8_t reg, uint8_t count, uint8_t *data) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(_address, count);

    for (uint8_t i = 0; i < count; i++) {
        data[i] = Wire.read();
    }
}