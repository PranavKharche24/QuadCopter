#include "MPU6050Sensor.h"

MPU6050Sensor::MPU6050Sensor() 
    : accel_raw_x_(0), accel_raw_y_(0), accel_raw_z_(0),
      gyro_raw_x_(0), gyro_raw_y_(0), gyro_raw_z_(0),
      elapsed_time_(0.0f), time_prev_(0) {
    
    // Initialize angle arrays
    for (int i = 0; i < 2; i++) {
        acceleration_angle_[i] = 0.0f;
        gyro_angle_[i] = 0.0f;
        total_angle_[i] = 0.0f;
    }
}

bool MPU6050Sensor::begin() {
    Wire.begin();
    
    // Wake up the MPU6050
    Wire.beginTransmission(MPU6050_ADDRESS);
    Wire.write(PWR_MGMT_1);
    Wire.write(0);
    if (Wire.endTransmission(true) != 0) {
        return false; // Failed to communicate with sensor
    }
    
    // Initialize timing
    time_prev_ = millis();
    
    return true;
}

void MPU6050Sensor::update() {
    // Update timing
    unsigned long current_time = millis();
    elapsed_time_ = (current_time - time_prev_) / 1000.0f;
    time_prev_ = current_time;
    
    // Read sensor data
    readAccelerometer();
    readGyroscope();
    
    // Calculate angles
    calculateAccelerationAngles();
    calculateGyroAngles();
    applyComplementaryFilter();
}

float MPU6050Sensor::getAngle(uint8_t axis) const {
    if (axis < 2) {
        return total_angle_[axis];
    }
    return 0.0f;
}

void MPU6050Sensor::readAccelerometer() {
    Wire.beginTransmission(MPU6050_ADDRESS);
    Wire.write(ACCEL_XOUT_H);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDRESS, 6, true);
    
    accel_raw_x_ = Wire.read() << 8 | Wire.read();
    accel_raw_y_ = Wire.read() << 8 | Wire.read();
    accel_raw_z_ = Wire.read() << 8 | Wire.read();
}

void MPU6050Sensor::readGyroscope() {
    Wire.beginTransmission(MPU6050_ADDRESS);
    Wire.write(GYRO_XOUT_H);
    Wire.endTransmission(false);
    Wire.requestFrom(MPU6050_ADDRESS, 4, true); // Only read X and Y gyro
    
    gyro_raw_x_ = Wire.read() << 8 | Wire.read();
    gyro_raw_y_ = Wire.read() << 8 | Wire.read();
}

void MPU6050Sensor::calculateAccelerationAngles() {
    // Convert raw values to g-force
    float accel_x = accel_raw_x_ / ACCEL_SCALE;
    float accel_y = accel_raw_y_ / ACCEL_SCALE;
    float accel_z = accel_raw_z_ / ACCEL_SCALE;
    
    // Calculate angles using Euler equations
    // X-axis angle (roll)
    acceleration_angle_[0] = atan(accel_y / sqrt(pow(accel_x, 2) + pow(accel_z, 2))) * RAD_TO_DEG;
    
    // Y-axis angle (pitch)
    acceleration_angle_[1] = atan(-accel_x / sqrt(pow(accel_y, 2) + pow(accel_z, 2))) * RAD_TO_DEG;
}

void MPU6050Sensor::calculateGyroAngles() {
    // Convert raw values to degrees per second
    gyro_angle_[0] = gyro_raw_x_ / GYRO_SCALE;
    gyro_angle_[1] = gyro_raw_y_ / GYRO_SCALE;
    
    // Convert to degrees by multiplying with elapsed time
    gyro_angle_[0] *= elapsed_time_;
    gyro_angle_[1] *= elapsed_time_;
}

void MPU6050Sensor::applyComplementaryFilter() {
    // Apply complementary filter to combine accelerometer and gyroscope data
    // X-axis angle
    total_angle_[0] = COMPLEMENTARY_FILTER_ALPHA * (total_angle_[0] + gyro_angle_[0]) + 
                      (1.0f - COMPLEMENTARY_FILTER_ALPHA) * acceleration_angle_[0];
    
    // Y-axis angle
    total_angle_[1] = COMPLEMENTARY_FILTER_ALPHA * (total_angle_[1] + gyro_angle_[1]) + 
                      (1.0f - COMPLEMENTARY_FILTER_ALPHA) * acceleration_angle_[1];
}
