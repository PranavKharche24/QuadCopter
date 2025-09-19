/**
 * @file main.cpp
 * @brief Quadcopter Balancing System
 * 
 * This program implements a two-motor balancing system for a quadcopter using:
 * - MPU6050 IMU sensor for orientation sensing
 * - PID controller for balance stabilization
 * - Motor controller for ESC management
 * 
 * @author Your Name
 * @date 2025
 */

#include <Arduino.h>
#include <Wire.h>
#include "Config.h"
#include "MPU6050Sensor.h"
#include "PIDController.h"
#include "MotorController.h"

// Global objects
MPU6050Sensor imu;
PIDController pid_controller(Config::DEFAULT_KP, Config::DEFAULT_KI, Config::DEFAULT_KD);
MotorController motors(Config::LEFT_MOTOR_PIN, Config::RIGHT_MOTOR_PIN);

// System state management
SystemState current_state = SystemState::INITIALIZING;
ErrorCode last_error = ErrorCode::NONE;

// Timing variables
unsigned long last_debug_print = 0;

/**
 * @brief Initialize all system components
 */
void setup() {
    // Initialize serial communication
    Serial.begin(Config::SERIAL_BAUD_RATE);
    Serial.println("=== Quadcopter Balancing System Starting ===");
    
    // Initialize IMU
    Serial.print("Initializing IMU... ");
    if (!imu.begin()) {
        Serial.println("FAILED!");
        last_error = ErrorCode::IMU_INIT_FAILED;
        current_state = SystemState::ERROR;
        return;
    }
    Serial.println("OK");
    
    // Configure PID controller
    Serial.print("Configuring PID controller... ");
    pid_controller.setOutputLimits(Config::PID_OUTPUT_MIN, Config::PID_OUTPUT_MAX);
    pid_controller.setIntegralThreshold(Config::INTEGRAL_THRESHOLD);
    pid_controller.enableIntegralThreshold(true);
    Serial.println("OK");
    
    // Initialize motors
    Serial.print("Initializing motors... ");
    motors.begin(Config::MOTOR_MIN_PULSE, Config::MOTOR_MAX_PULSE);
    motors.setBaseThrottle(Config::DEFAULT_THROTTLE);
    Serial.println("OK");
    
    // Transition to arming state
    current_state = SystemState::ARMING;
    Serial.println("System initialized successfully!");
    Serial.println("Arming motors in " + String(Config::ARM_DELAY_MS / 1000) + " seconds...");
    Serial.println("Make sure propellers are attached and area is clear!");
}

/**
 * @brief Main control loop
 */
void loop() {
    switch (current_state) {
        case SystemState::INITIALIZING:
            // Should not reach here if setup() completed successfully
            handleError();
            break;
            
        case SystemState::ARMING:
            armMotors();
            break;
            
        case SystemState::READY:
        case SystemState::BALANCING:
            performBalancingControl();
            break;
            
        case SystemState::ERROR:
            handleError();
            break;
            
        case SystemState::EMERGENCY_STOP:
            handleEmergencyStop();
            break;
    }
    
    // Debug output
    if (Config::ENABLE_SERIAL_DEBUG && 
        (millis() - last_debug_print) > Config::DEBUG_PRINT_INTERVAL_MS) {
        printDebugInfo();
        last_debug_print = millis();
    }
    
    // Small delay to prevent overwhelming the system
    delay(Config::LOOP_DELAY_MS);
}

/**
 * @brief Arm the motors and transition to ready state
 */
void armMotors() {
    static bool arming_started = false;
    static unsigned long arm_start_time = 0;
    
    if (!arming_started) {
        Serial.println("Starting motor arming sequence...");
        motors.armMotors();
        arm_start_time = millis();
        arming_started = true;
    }
    
    // Check if arming is complete
    if ((millis() - arm_start_time) > Config::ARM_DELAY_MS) {
        current_state = SystemState::READY;
        Serial.println("Motors armed! System ready for balancing.");
        Serial.println("The system will now attempt to balance.");
    }
}

/**
 * @brief Perform the main balancing control loop
 */
void performBalancingControl() {
    // Update IMU readings
    imu.update();
    
    // Get current pitch angle (Y-axis)
    float current_angle = imu.getPitch();
    
    // Safety check - if angle is too extreme, emergency stop
    const float MAX_SAFE_ANGLE = 45.0f; // degrees
    if (abs(current_angle) > MAX_SAFE_ANGLE) {
        Serial.println("EMERGENCY: Angle limit exceeded!");
        current_state = SystemState::EMERGENCY_STOP;
        return;
    }
    
    // Calculate PID output
    double pid_output = pid_controller.calculate(
        Config::DESIRED_ANGLE,  // Setpoint
        current_angle,          // Process variable
        imu.getElapsedTime()    // Delta time
    );
    
    // Apply motor control
    motors.setMotorSpeeds(pid_output);
    
    // Update state to balancing if we were in ready
    if (current_state == SystemState::READY) {
        current_state = SystemState::BALANCING;
    }
}

/**
 * @brief Handle error conditions
 */
void handleError() {
    // Stop all motors
    motors.emergencyStop();
    
    // Print error information
    Serial.print("ERROR: ");
    switch (last_error) {
        case ErrorCode::IMU_INIT_FAILED:
            Serial.println("IMU initialization failed");
            break;
        case ErrorCode::MOTOR_INIT_FAILED:
            Serial.println("Motor initialization failed");
            break;
        case ErrorCode::ANGLE_LIMIT_EXCEEDED:
            Serial.println("Angle limit exceeded");
            break;
        case ErrorCode::COMMUNICATION_ERROR:
            Serial.println("Communication error");
            break;
        default:
            Serial.println("Unknown error");
            break;
    }
    
    // System halted - manual reset required
    Serial.println("System halted. Please reset to continue.");
    while (true) {
        delay(1000);
    }
}

/**
 * @brief Handle emergency stop situation
 */
void handleEmergencyStop() {
    // Immediately stop all motors
    motors.emergencyStop();
    
    Serial.println("EMERGENCY STOP ACTIVATED");
    Serial.println("All motors stopped. System requires reset.");
    
    // Flash an LED or provide other visual indication if available
    // For now, just halt the system
    current_state = SystemState::ERROR;
    last_error = ErrorCode::ANGLE_LIMIT_EXCEEDED;
}

/**
 * @brief Print debug information to serial
 */
void printDebugInfo() {
    Serial.print("State: ");
    switch (current_state) {
        case SystemState::INITIALIZING: Serial.print("INIT"); break;
        case SystemState::ARMING: Serial.print("ARMING"); break;
        case SystemState::READY: Serial.print("READY"); break;
        case SystemState::BALANCING: Serial.print("BALANCING"); break;
        case SystemState::ERROR: Serial.print("ERROR"); break;
        case SystemState::EMERGENCY_STOP: Serial.print("E-STOP"); break;
    }
    
    Serial.print(" | Pitch: ");
    Serial.print(imu.getPitch(), 2);
    Serial.print("° | Roll: ");
    Serial.print(imu.getRoll(), 2);
    Serial.print("° | PID: ");
    Serial.print(pid_controller.getOutput(), 2);
    Serial.print(" | Throttle: ");
    Serial.print(motors.getBaseThrottle());
    Serial.print(" | Armed: ");
    Serial.println(motors.isArmed() ? "YES" : "NO");
}
