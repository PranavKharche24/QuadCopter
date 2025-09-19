#pragma once

#include <Arduino.h>
#include <Wire.h>
#include <cmath>

/**
 * @brief MPU6050 sensor class for handling IMU operations
 * 
 * This class provides a clean interface for reading accelerometer and gyroscope
 * data from the MPU6050 sensor and calculating orientation angles.
 */
class MPU6050Sensor {
private:
    // Raw sensor data
    int16_t accel_raw_x_, accel_raw_y_, accel_raw_z_;
    int16_t gyro_raw_x_, gyro_raw_y_, gyro_raw_z_;
    
    // Processed angle data
    float acceleration_angle_[2];
    float gyro_angle_[2];
    float total_angle_[2];
    
    // Timing variables
    float elapsed_time_;
    unsigned long time_prev_;
    
    // Constants
    static constexpr float RAD_TO_DEG = 180.0f / 3.141592654f;
    static constexpr float ACCEL_SCALE = 16384.0f;
    static constexpr float GYRO_SCALE = 131.0f;
    static constexpr float COMPLEMENTARY_FILTER_ALPHA = 0.98f;
    static constexpr uint8_t MPU6050_ADDRESS = 0x68;
    static constexpr uint8_t PWR_MGMT_1 = 0x6B;
    static constexpr uint8_t ACCEL_XOUT_H = 0x3B;
    static constexpr uint8_t GYRO_XOUT_H = 0x43;

public:
    /**
     * @brief Constructor for MPU6050Sensor
     */
    MPU6050Sensor();
    
    /**
     * @brief Initialize the MPU6050 sensor
     * @return true if initialization successful, false otherwise
     */
    bool begin();
    
    /**
     * @brief Update sensor readings and calculate angles
     */
    void update();
    
    /**
     * @brief Get the current angle for the specified axis
     * @param axis 0 for X-axis, 1 for Y-axis
     * @return Angle in degrees
     */
    float getAngle(uint8_t axis) const;
    
    /**
     * @brief Get the X-axis angle (roll)
     * @return Roll angle in degrees
     */
    float getRoll() const { return total_angle_[0]; }
    
    /**
     * @brief Get the Y-axis angle (pitch)
     * @return Pitch angle in degrees
     */
    float getPitch() const { return total_angle_[1]; }
    
    /**
     * @brief Get the elapsed time since last update
     * @return Elapsed time in seconds
     */
    float getElapsedTime() const { return elapsed_time_; }

private:
    /**
     * @brief Read raw accelerometer data
     */
    void readAccelerometer();
    
    /**
     * @brief Read raw gyroscope data
     */
    void readGyroscope();
    
    /**
     * @brief Calculate angles from accelerometer data
     */
    void calculateAccelerationAngles();
    
    /**
     * @brief Calculate angles from gyroscope data
     */
    void calculateGyroAngles();
    
    /**
     * @brief Apply complementary filter to combine accel and gyro data
     */
    void applyComplementaryFilter();
};
