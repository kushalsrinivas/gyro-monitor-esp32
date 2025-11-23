#include <Arduino.h>
#include <Wire.h>
#include <MPU6050_tockn.h>

// ----- MPU6050 -----
MPU6050 mpu(Wire);

// Custom I2C pins
#define SDA_PIN 33
#define SCL_PIN 32

unsigned long lastUpdate = 0;

void setup()
{
    Serial.begin(115200);

    // ----- I2C + MPU init -----
    Wire.begin(SDA_PIN, SCL_PIN);
    mpu.begin();
    delay(1000);
    mpu.calcGyroOffsets(true);

    // Print header for Serial Plotter
    Serial.println("AccelX,AccelY,AccelZ,GyroX,GyroY,GyroZ");
}

void loop()
{
    mpu.update();

    if (millis() - lastUpdate > 50)
    { // Update at 20Hz
        lastUpdate = millis();

        // Get current readings
        float accelX = mpu.getAccX();
        float accelY = mpu.getAccY();
        float accelZ = mpu.getAccZ();
        float gyroX = mpu.getGyroX();
        float gyroY = mpu.getGyroY();
        float gyroZ = mpu.getGyroZ();

        // Print data in CSV format for Serial Plotter
        Serial.print(accelX);
        Serial.print(",");
        Serial.print(accelY);
        Serial.print(",");
        Serial.print(accelZ);
        Serial.print(",");
        Serial.print(gyroX);
        Serial.print(",");
        Serial.print(gyroY);
        Serial.print(",");
        Serial.println(gyroZ);
    }
}
