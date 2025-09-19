#pragma once

#include <Arduino.h>

/**
 * @brief PID Controller class for implementing Proportional-Integral-Derivative control
 * 
 * This class provides a reusable PID controller implementation with configurable
 * parameters and output limiting.
 */
class PIDController {
private:
    // PID parameters
    double kp_;              // Proportional gain
    double ki_;              // Integral gain  
    double kd_;              // Derivative gain
    
    // PID calculation variables
    double previous_error_;  // Previous error for derivative calculation
    double integral_;        // Accumulated integral term
    double output_;          // Current PID output
    
    // Output limits
    double output_min_;      // Minimum output value
    double output_max_;      // Maximum output value
    
    // Integral windup protection
    double integral_min_;    // Minimum integral value
    double integral_max_;    // Maximum integral value
    bool integral_active_;   // Whether integral term is active
    double integral_threshold_; // Error threshold for integral activation

public:
    /**
     * @brief Constructor for PIDController
     * @param kp Proportional gain
     * @param ki Integral gain
     * @param kd Derivative gain
     */
    PIDController(double kp, double ki, double kd);
    
    /**
     * @brief Set PID gains
     * @param kp Proportional gain
     * @param ki Integral gain
     * @param kd Derivative gain
     */
    void setGains(double kp, double ki, double kd);
    
    /**
     * @brief Set output limits
     * @param min Minimum output value
     * @param max Maximum output value
     */
    void setOutputLimits(double min, double max);
    
    /**
     * @brief Set integral limits for windup protection
     * @param min Minimum integral value
     * @param max Maximum integral value
     */
    void setIntegralLimits(double min, double max);
    
    /**
     * @brief Set integral activation threshold
     * @param threshold Error threshold below which integral term becomes active
     */
    void setIntegralThreshold(double threshold);
    
    /**
     * @brief Enable or disable integral term based on error threshold
     * @param enable True to enable threshold-based integral activation
     */
    void enableIntegralThreshold(bool enable);
    
    /**
     * @brief Calculate PID output
     * @param setpoint Desired value
     * @param process_variable Current measured value
     * @param delta_time Time elapsed since last calculation (seconds)
     * @return PID output value
     */
    double calculate(double setpoint, double process_variable, double delta_time);
    
    /**
     * @brief Reset the PID controller state
     */
    void reset();
    
    /**
     * @brief Get the last calculated output
     * @return Last PID output value
     */
    double getOutput() const { return output_; }
    
    /**
     * @brief Get individual PID terms for debugging
     */
    double getProportionalTerm() const;
    double getIntegralTerm() const;
    double getDerivativeTerm() const;
    
    /**
     * @brief Get current gains
     */
    double getKp() const { return kp_; }
    double getKi() const { return ki_; }
    double getKd() const { return kd_; }

private:
    /**
     * @brief Constrain value within limits
     * @param value Value to constrain
     * @param min Minimum limit
     * @param max Maximum limit
     * @return Constrained value
     */
    double constrain(double value, double min, double max) const;
};
