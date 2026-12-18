// ADXL345.cpp
#include "ADXL345.h"

ADXL345::ADXL345(uint8_t addr) : _address(addr) {}

// Initialize the accelerometer
bool ADXL345::begin() {
    Wire.begin();
    writeRegister(0x2D, 0x08); // Power control: Set measurement mode
    return true;
}

void ADXL345::sleep() {
    writeRegister(0x2D, 0x00); // Put ADXL345 into sleep mode
}

void ADXL345::calibrate() {
    int32_t sumX = 0, sumY = 0, sumZ = 0;
    const int samples = 100;

    for (int i = 0; i < samples; i++) {
        uint8_t buffer[6];
        readRegisters(0x32, 6, buffer);

        int16_t rawX = (int16_t)((buffer[1] << 8) | buffer[0]);
        int16_t rawY = (int16_t)((buffer[3] << 8) | buffer[2]);
        int16_t rawZ = (int16_t)((buffer[5] << 8) | buffer[4]);

        sumX += rawX;
        sumY += rawY;
        sumZ += rawZ;

        delay(10); // Small delay between readings
    }

    _offsetX = (sumX / (float)samples) * 0.0039;
    _offsetY = (sumY / (float)samples) * 0.0039;
    _offsetZ = ((sumZ / (float)samples) * 0.0039) - 1.0; // Subtract 1g for Z-axis
}

void ADXL345::getCalibration(float &offsetX, float &offsetY, float &offsetZ) {
    offsetX = _offsetX;
    offsetY = _offsetY;
    offsetZ = _offsetZ;
}

void ADXL345::setCalibration(float offsetX, float offsetY, float offsetZ) {
    _offsetX = offsetX;
    _offsetY = offsetY;
    _offsetZ = offsetZ;
}

void ADXL345::getAcceleration(float &x, float &y, float &z) {
    uint8_t buffer[6];
    readRegisters(0x32, 6, buffer);

    int16_t rawX = (int16_t)((buffer[1] << 8) | buffer[0]);
    int16_t rawY = (int16_t)((buffer[3] << 8) | buffer[2]);
    int16_t rawZ = (int16_t)((buffer[5] << 8) | buffer[4]);

    float scale = 0.0039; // Scale factor for ±2g range
    x = (rawX * scale) - _offsetX;
    y = (rawY * scale) - _offsetY;
    z = (rawZ * scale) - _offsetZ;
}

void ADXL345::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void ADXL345::readRegisters(uint8_t reg, uint8_t count, uint8_t *data) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(_address, count);

    for (uint8_t i = 0; i < count; i++) {
        data[i] = Wire.read();
    }
}