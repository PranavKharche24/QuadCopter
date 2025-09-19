#pragma once

#include <Arduino.h>
#include <Servo.h>

/**
 * @brief Motor controller class for managing ESC-controlled motors
 * 
 * This class provides a clean interface for controlling brushless motors
 * through Electronic Speed Controllers (ESCs) using PWM signals.
 */
class MotorController {
private:
    Servo left_motor_;       // Left motor ESC
    Servo right_motor_;      // Right motor ESC
    
    uint8_t left_pin_;       // Pin for left motor
    uint8_t right_pin_;      // Pin for right motor
    
    uint16_t min_pulse_;     // Minimum pulse width (microseconds)
    uint16_t max_pulse_;     // Maximum pulse width (microseconds)
    uint16_t base_throttle_; // Base throttle value
    
    bool motors_armed_;      // Whether motors are armed and ready
    
    // Safety limits
    static constexpr uint16_t DEFAULT_MIN_PULSE = 1000;
    static constexpr uint16_t DEFAULT_MAX_PULSE = 2000;
    static constexpr uint16_t DEFAULT_BASE_THROTTLE = 1150;
    static constexpr uint16_t ARM_DELAY_MS = 7000;

public:
    /**
     * @brief Constructor for MotorController
     * @param left_pin Pin number for left motor ESC
     * @param right_pin Pin number for right motor ESC
     */
    MotorController(uint8_t left_pin, uint8_t right_pin);
    
    /**
     * @brief Initialize the motor controller
     * @param min_pulse Minimum pulse width in microseconds (default: 1000)
     * @param max_pulse Maximum pulse width in microseconds (default: 2000)
     */
    void begin(uint16_t min_pulse = DEFAULT_MIN_PULSE, 
               uint16_t max_pulse = DEFAULT_MAX_PULSE);
    
    /**
     * @brief Arm the motors (required before flight)
     * This sends minimum pulse width to ESCs and waits for them to initialize
     */
    void armMotors();
    
    /**
     * @brief Set base throttle value
     * @param throttle Base throttle in microseconds
     */
    void setBaseThrottle(uint16_t throttle);
    
    /**
     * @brief Get current base throttle
     * @return Base throttle in microseconds
     */
    uint16_t getBaseThrottle() const { return base_throttle_; }
    
    /**
     * @brief Set motor speeds with PID correction
     * @param pid_output PID controller output for balance correction
     */
    void setMotorSpeeds(double pid_output);
    
    /**
     * @brief Set individual motor speeds
     * @param left_speed Left motor speed in microseconds
     * @param right_speed Right motor speed in microseconds
     */
    void setMotorSpeeds(uint16_t left_speed, uint16_t right_speed);
    
    /**
     * @brief Stop all motors (set to minimum speed)
     */
    void stopMotors();
    
    /**
     * @brief Emergency stop - immediately stop all motors
     */
    void emergencyStop();
    
    /**
     * @brief Check if motors are armed
     * @return True if motors are armed and ready
     */
    bool isArmed() const { return motors_armed_; }
    
    /**
     * @brief Get pulse width limits
     */
    uint16_t getMinPulse() const { return min_pulse_; }
    uint16_t getMaxPulse() const { return max_pulse_; }

private:
    /**
     * @brief Constrain pulse width within safe limits
     * @param pulse Pulse width to constrain
     * @return Constrained pulse width
     */
    uint16_t constrainPulse(uint16_t pulse) const;
};
