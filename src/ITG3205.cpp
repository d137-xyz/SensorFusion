// ITG3205.cpp
#include "ITG3205.h"

ITG3205::ITG3205(uint8_t addr) : _address(addr), _biasX(0), _biasY(0), _biasZ(0) {}

// Initialize the gyroscope
bool ITG3205::begin() {
    Wire.begin();
    writeRegister(0x3E, 0x00); // Power management: Wake up
    writeRegister(0x15, 0x07); // Set sample rate
    writeRegister(0x16, 0x18); // Set full scale range and low-pass filter

    //calibrate();
    return true;
}

void ITG3205::sleep() {
    writeRegister(0x3E, 0x40); // Set sleep mode
}

void ITG3205::calibrate() {
    const int samples = 100;
    int32_t sumX = 0, sumY = 0, sumZ = 0; // Using int32_t to prevent overflow

    for (int i = 0; i < samples; i++) {
        uint8_t buffer[6];
        readRegisters(0x1D, 6, buffer);

        int16_t rawX = (int16_t)((buffer[0] << 8) | buffer[1]);
        int16_t rawY = (int16_t)((buffer[2] << 8) | buffer[3]);
        int16_t rawZ = (int16_t)((buffer[4] << 8) | buffer[5]);

        sumX += rawX;
        sumY += rawY;
        sumZ += rawZ;

        delay(10); // Small delay between readings
    }

    _biasX = (sumX / (float)samples) / 14.375; // Convert bias to dps
    _biasY = (sumY / (float)samples) / 14.375;
    _biasZ = (sumZ / (float)samples) / 14.375;
}

void ITG3205::getCalibration(float &biasX, float &biasY, float &biasZ) {
    biasX = _biasX;
    biasY = _biasY;
    biasZ = _biasZ;
}

void ITG3205::setCalibration(float biasX, float biasY, float biasZ) {
    _biasX = biasX;
    _biasY = biasY;
    _biasZ = biasZ;
}

void ITG3205::getRotation(float &x, float &y, float &z) {
    uint8_t buffer[6];
    readRegisters(0x1D, 6, buffer);

    int16_t rawX = (int16_t)((buffer[0] << 8) | buffer[1]);
    int16_t rawY = (int16_t)((buffer[2] << 8) | buffer[3]);
    int16_t rawZ = (int16_t)((buffer[4] << 8) | buffer[5]);

    float scale = 1.0 / 14.375; // Scale factor for °/s
    x = rawX * scale - _biasX;
    y = rawY * scale - _biasY;
    z = rawZ * scale - _biasZ;
}

void ITG3205::writeRegister(uint8_t reg, uint8_t value) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();
}

void ITG3205::readRegisters(uint8_t reg, uint8_t count, uint8_t *data) {
    Wire.beginTransmission(_address);
    Wire.write(reg);
    Wire.endTransmission(false);
    Wire.requestFrom(_address, count);

    for (uint8_t i = 0; i < count; i++) {
        data[i] = Wire.read();
    }
}