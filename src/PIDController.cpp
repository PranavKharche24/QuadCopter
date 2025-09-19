#include "PIDController.h"

PIDController::PIDController(double kp, double ki, double kd)
    : kp_(kp), ki_(ki), kd_(kd),
      previous_error_(0.0), integral_(0.0), output_(0.0),
      output_min_(-1000.0), output_max_(1000.0),
      integral_min_(-1000.0), integral_max_(1000.0),
      integral_active_(false), integral_threshold_(3.0) {
}

void PIDController::setGains(double kp, double ki, double kd) {
    kp_ = kp;
    ki_ = ki;
    kd_ = kd;
}

void PIDController::setOutputLimits(double min, double max) {
    output_min_ = min;
    output_max_ = max;
}

void PIDController::setIntegralLimits(double min, double max) {
    integral_min_ = min;
    integral_max_ = max;
}

void PIDController::setIntegralThreshold(double threshold) {
    integral_threshold_ = threshold;
}

void PIDController::enableIntegralThreshold(bool enable) {
    integral_active_ = enable;
}

double PIDController::calculate(double setpoint, double process_variable, double delta_time) {
    // Calculate error
    double error = setpoint - process_variable;
    
    // Proportional term
    double proportional = kp_ * error;
    
    // Integral term with windup protection
    if (!integral_active_ || (abs(error) < integral_threshold_)) {
        integral_ += ki_ * error * delta_time;
        integral_ = constrain(integral_, integral_min_, integral_max_);
    }
    
    // Derivative term
    double derivative = 0.0;
    if (delta_time > 0.0) {
        derivative = kd_ * (error - previous_error_) / delta_time;
    }
    
    // Calculate total output
    output_ = proportional + integral_ + derivative;
    output_ = constrain(output_, output_min_, output_max_);
    
    // Store error for next iteration
    previous_error_ = error;
    
    return output_;
}

void PIDController::reset() {
    previous_error_ = 0.0;
    integral_ = 0.0;
    output_ = 0.0;
}

double PIDController::getProportionalTerm() const {
    return kp_ * previous_error_;
}

double PIDController::getIntegralTerm() const {
    return integral_;
}

double PIDController::getDerivativeTerm() const {
    // This is an approximation since we don't store the last derivative
    return kd_ * previous_error_;
}

double PIDController::constrain(double value, double min, double max) const {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
