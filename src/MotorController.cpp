#include "MotorController.h"

MotorController::MotorController(uint8_t left_pin, uint8_t right_pin)
    : left_pin_(left_pin), right_pin_(right_pin),
      min_pulse_(DEFAULT_MIN_PULSE), max_pulse_(DEFAULT_MAX_PULSE),
      base_throttle_(DEFAULT_BASE_THROTTLE), motors_armed_(false) {
}

void MotorController::begin(uint16_t min_pulse, uint16_t max_pulse) {
    min_pulse_ = min_pulse;
    max_pulse_ = max_pulse;
    
    // Attach servos to pins
    left_motor_.attach(left_pin_);
    right_motor_.attach(right_pin_);
    
    // Initialize motors to minimum pulse width
    left_motor_.writeMicroseconds(min_pulse_);
    right_motor_.writeMicroseconds(min_pulse_);
}

void MotorController::armMotors() {
    if (motors_armed_) {
        return; // Already armed
    }
    
    // Send minimum pulse to both ESCs
    left_motor_.writeMicroseconds(min_pulse_);
    right_motor_.writeMicroseconds(min_pulse_);
    
    // Wait for ESCs to initialize
    delay(ARM_DELAY_MS);
    
    motors_armed_ = true;
}

void MotorController::setBaseThrottle(uint16_t throttle) {
    base_throttle_ = constrainPulse(throttle);
}

void MotorController::setMotorSpeeds(double pid_output) {
    if (!motors_armed_) {
        return; // Motors not armed, don't send commands
    }
    
    // Calculate motor speeds with PID correction
    uint16_t left_speed = static_cast<uint16_t>(base_throttle_ + pid_output);
    uint16_t right_speed = static_cast<uint16_t>(base_throttle_ - pid_output);
    
    // Constrain to safe limits
    left_speed = constrainPulse(left_speed);
    right_speed = constrainPulse(right_speed);
    
    // Send commands to motors
    left_motor_.writeMicroseconds(left_speed);
    right_motor_.writeMicroseconds(right_speed);
}

void MotorController::setMotorSpeeds(uint16_t left_speed, uint16_t right_speed) {
    if (!motors_armed_) {
        return; // Motors not armed, don't send commands
    }
    
    // Constrain to safe limits
    left_speed = constrainPulse(left_speed);
    right_speed = constrainPulse(right_speed);
    
    // Send commands to motors
    left_motor_.writeMicroseconds(left_speed);
    right_motor_.writeMicroseconds(right_speed);
}

void MotorController::stopMotors() {
    left_motor_.writeMicroseconds(min_pulse_);
    right_motor_.writeMicroseconds(min_pulse_);
}

void MotorController::emergencyStop() {
    stopMotors();
    motors_armed_ = false;
}

uint16_t MotorController::constrainPulse(uint16_t pulse) const {
    if (pulse < min_pulse_) return min_pulse_;
    if (pulse > max_pulse_) return max_pulse_;
    return pulse;
}
