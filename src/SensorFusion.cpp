#include "SensorFusion.h"

#define RAD_TO_DEG 57.2957795

SensorFusion::SensorFusion() : roll(0), pitch(0), yaw(0), lastUpdateTime(0) {}

bool SensorFusion::begin() {
    // Perform initialization if necessary
    Serial.println("Fusion library initialized.");
    return true;
}

void SensorFusion::update(float accelX, float accelY, float accelZ, 
                    float gyroX, float gyroY, float gyroZ, 
                    float magX, float magY, float magZ) {
    
    unsigned long currentTime = millis();
    float dt = (currentTime - lastUpdateTime) / 1000.0; // seconds
    lastUpdateTime = currentTime;

    //normalize accelerometer
    float accelMag = sqrt(accelX * accelX + accelY * accelY + accelZ * accelZ);
    accelX /= accelMag; accelY /= accelMag; accelZ /= accelMag;

    //normalize magnotometer
    float magMag = sqrt(magX * magX + magY * magY + magZ * magZ);
    if (magMag > 0.0f) {
      magX /= magMag;
      magY /= magMag;
      magZ /= magMag;
    } else {
      magX = magY = magZ = 0.0f; // Handle invalid magnetometer values
    }

    //calculate anguler velocity
    roll += gyroX * dt;
    pitch += gyroY * dt;
    yaw += gyroZ * dt;

    float pitchAccel = atan2(-accelX, sqrt(accelY * accelY + accelZ * accelZ)) * RAD_TO_DEG;
    float rollAccel = atan2(accelY, accelZ) * RAD_TO_DEG;

    //apply complementry filter
    pitch = 0.98 * pitch + 0.02 * pitchAccel;
    roll = 0.98 * roll + 0.02 * rollAccel;

    float cosPitch = cos(pitch * DEG_TO_RAD);
    float sinPitch = sin(pitch * DEG_TO_RAD);
    float cosRoll = cos(roll * DEG_TO_RAD);
    float sinRoll = sin(roll * DEG_TO_RAD);

    float Bx = magX * cosPitch + magZ * sinPitch;
    float By = magX * sinRoll * sinPitch + magY * cosRoll - magZ * sinRoll * cosPitch;


    if (magY != 0 || magX != 0) {
      yaw = atan2(By, Bx) * RAD_TO_DEG;
      yaw += MAGNETIC_DECLINATION += YAW_ERROR;
    if (yaw < 0) yaw += 360.0; // Normalize to [0, 360] or [-180, 180]
    if (yaw >= 360) yaw -= 360;
    }
}

void SensorFusion::getOrientation(float &rollOut, float &pitchOut, float &yawOut) {
    rollOut = roll;
    pitchOut = pitch;
    yawOut = yaw;
}

void SensorFusion::setDeclination(float m_dec) {
    MAGNETIC_DECLINATION = m_dec;
}

void SensorFusion::setYawError(float y_error) {
    YAW_ERROR = y_error;
}