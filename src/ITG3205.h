// ITG3205.h
#ifndef ITG3205_H
#define ITG3205_H

#include "Arduino.h"
#include "Wire.h"

class ITG3205 {
public:
    ITG3205(uint8_t addr = 0x68); // Default I2C address for ITG3205

    bool begin();
    void sleep();
    void getRotation(float &x, float &y, float &z);
    void calibrate();
    void getCalibration(float &biasX, float &biasY, float &biasZ);
    void setCalibration(float biasX, float biasY, float biasZ);


private:
    uint8_t _address;
    float _biasX;      // Bias for the X-axis
    float _biasY;      // Bias for the Y-axis
    float _biasZ;      // Bias for the Z-axis
    
    void writeRegister(uint8_t reg, uint8_t value);
    void readRegisters(uint8_t reg, uint8_t count, uint8_t *data);
};

#endif