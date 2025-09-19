#pragma once

#include <Arduino.h>

/**
 * @brief Configuration constants for the quadcopter balancing system
 */
namespace Config {
    // Serial communication
    constexpr uint32_t SERIAL_BAUD_RATE = 250000;
    
    // Motor pin assignments
    constexpr uint8_t LEFT_MOTOR_PIN = 5;
    constexpr uint8_t RIGHT_MOTOR_PIN = 3;
    
    // PID controller parameters
    constexpr double DEFAULT_KP = 3.55;
    constexpr double DEFAULT_KI = 0.005;
    constexpr double DEFAULT_KD = 2.05;
    
    // PID output limits
    constexpr double PID_OUTPUT_MIN = -1000.0;
    constexpr double PID_OUTPUT_MAX = 1000.0;
    
    // Integral windup protection
    constexpr double INTEGRAL_THRESHOLD = 3.0;  // degrees
    
    // Motor control
    constexpr uint16_t MOTOR_MIN_PULSE = 1000;  // microseconds
    constexpr uint16_t MOTOR_MAX_PULSE = 2000;  // microseconds
    constexpr uint16_t DEFAULT_THROTTLE = 1150; // microseconds
    
    // Balance control
    constexpr float DESIRED_ANGLE = 0.0f;       // degrees
    
    // Timing
    constexpr uint32_t LOOP_DELAY_MS = 10;      // Main loop delay
    constexpr uint32_t ARM_DELAY_MS = 7000;     // Motor arming delay
    
    // Debug settings
    constexpr bool ENABLE_SERIAL_DEBUG = true;
    constexpr uint32_t DEBUG_PRINT_INTERVAL_MS = 100;
}

/**
 * @brief System states for the quadcopter
 */
enum class SystemState {
    INITIALIZING,
    ARMING,
    READY,
    BALANCING,
    ERROR,
    EMERGENCY_STOP
};

/**
 * @brief Error codes for the system
 */
enum class ErrorCode {
    NONE = 0,
    IMU_INIT_FAILED,
    MOTOR_INIT_FAILED,
    ANGLE_LIMIT_EXCEEDED,
    COMMUNICATION_ERROR
};
