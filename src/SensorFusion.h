// SensorFusion.h
#ifndef SENSORFUSION_H
#define SENSORFUSION_H

#include "Arduino.h"

class SensorFusion {
public:
    SensorFusion();

    // Initialization
    bool begin();

    // Update with raw sensor data
    void update(float accelX, float accelY, float accelZ, 
                float gyroX, float gyroY, float gyroZ, 
                float magX, float magY, float magZ);

    // Get orientation
    void getOrientation(float &roll, float &pitch, float &yaw);

    void setDeclination(float m_dec);
    void setYawError(float y_error);

private:
    // Orientation values
    float roll;
    float pitch;
    float yaw;

    float MAGNETIC_DECLINATION = 0.0;
    float YAW_ERROR = 0.0;

    // Time tracking
    unsigned long lastUpdateTime;
};

#endif