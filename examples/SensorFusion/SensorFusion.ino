#include <Wire.h>
#include "ADXL345.h"
#include "ITG3205.h"
#include "QMC5883L.h"
#include "SensorFusion.h"

// Create sensor objects
ADXL345 accelerometer;
ITG3205 gyroscope;
QMC5883L magnetometer;
SensorFusion fusion;

void setup() {
    Serial.begin(115200);
    Wire.begin(10, 9);   //Start wire

    // Initialize sensors
    if (!accelerometer.begin()) Serial.println("Failed to initialize ADXL345!");
    if (!gyroscope.begin()) Serial.println("Failed to initialize ITG3205!");
    if (!magnetometer.begin()) Serial.println("Failed to initialize QMC5883L!");

    // Initialize fusion library
    fusion.begin();
}

void loop() {
    // Variables for sensor data
    float accelX, accelY, accelZ;
    float gyroX, gyroY, gyroZ;
    float magX, magY, magZ;

    // Get data from sensors
    accelerometer.getAcceleration(accelX, accelY, accelZ);
    gyroscope.getRotation(gyroX, gyroY, gyroZ);
    magnetometer.getHeading(magX, magY, magZ);

    // Update fusion algorithm
    fusion.update(accelX, accelY, accelZ, gyroX, gyroY, gyroZ, magX, magY, magZ);

    // Get orientation
    float roll, pitch, yaw;
    fusion.getOrientation(roll, pitch, yaw);

    Serial.print(roll);
    Serial.print("/");
    Serial.print(pitch);
    Serial.print("/");
    Serial.println(yaw);

    delay(10); // Update interval
}