#ifndef ADXL345_H
#define ADXL345_H

#include "Arduino.h"
#include "Wire.h"

class ADXL345 {
public:
    ADXL345(uint8_t addr = 0x53); // Default I2C address for ADXL345

    bool begin();
    void sleep();
    void calibrate();
    void getAcceleration(float &x, float &y, float &z);
    void getCalibration(float &offsetX, float &offsetY, float &offsetZ);
    void setCalibration(float offsetX, float offsetY, float offsetZ);

private:
    uint8_t _address;
    float _offsetX = 0, _offsetY = 0, _offsetZ = 0;
    float _scaleX = 1.0, _scaleY = 1.0, _scaleZ = 1.0;
    
    void writeRegister(uint8_t reg, uint8_t value);
    void readRegisters(uint8_t reg, uint8_t count, uint8_t *data);
};

#endif