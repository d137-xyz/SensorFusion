// QMC5883L.h
#ifndef QMC5883L_H
#define QMC5883L_H

#include "Arduino.h"
#include "Wire.h"

class QMC5883L {
public:
    QMC5883L(uint8_t addr = 0x0D); // Default I2C address for QMC5883L

    bool begin();
    void sleep();
    void calibrate();
    void getHeading(float &x, float &y, float &z);
    void getCalibration(float &offsetX, float &offsetY, float &offsetZ, float &scaleX, float &scaleY, float &scaleZ);
    void setCalibration(float offsetX, float offsetY, float offsetZ, float scaleX, float scaleY, float scaleZ);

private:
    uint8_t _address;
    float _offsetX = 0, _offsetY = 0, _offsetZ = 0;
    float _scaleX = 1.0, _scaleY = 1.0, _scaleZ = 1.0;
    
    void writeRegister(uint8_t reg, uint8_t value);
    void readRegisters(uint8_t reg, uint8_t count, uint8_t *data);
};

#endif