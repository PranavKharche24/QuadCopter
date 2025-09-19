# Quadcopter Balancing System

A sophisticated C++ implementation of a two-motor quadcopter balancing system for ESP32 using PlatformIO.

## Overview

This project implements a self-balancing quadcopter system that uses:
- **MPU6050 IMU sensor** for real-time orientation sensing
- **PID controller** for precise balance stabilization
- **ESC motor control** for brushless motor management
- **Object-oriented C++** design for maintainable and extensible code

## Features

### 🚁 Core Functionality
- Real-time IMU data processing with complementary filter
- Advanced PID control with integral windup protection
- Safe motor control with proper ESC initialization
- Emergency stop and safety limits
- Comprehensive error handling and system state management

### 🛡️ Safety Features
- Motor arming sequence with proper ESC initialization
- Angle limit monitoring with emergency stop
- Output limiting and constraint checking
- System state management with error recovery

### 🔧 Code Quality
- Object-oriented design with clear separation of concerns
- Comprehensive documentation and comments
- Configurable parameters through config file
- Debugging and monitoring capabilities

## Hardware Requirements

- ESP32 development board (FM DevKit)
- MPU6050 6-axis IMU sensor
- 2x Brushless motors with ESCs
- Appropriate power supply for motors

## Pin Configuration

| Component | Pin | Description |
|-----------|-----|-------------|
| Left Motor ESC | 5 | PWM signal for left motor control |
| Right Motor ESC | 3 | PWM signal for right motor control |
| MPU6050 SDA | 21 | I2C data line (default ESP32) |
| MPU6050 SCL | 22 | I2C clock line (default ESP32) |

## Project Structure

```
├── include/
│   ├── Config.h           # System configuration and constants
│   ├── MPU6050Sensor.h    # IMU sensor interface
│   ├── PIDController.h    # PID controller class
│   └── MotorController.h  # Motor control interface
├── src/
│   ├── main.cpp           # Main application logic
│   ├── MPU6050Sensor.cpp  # IMU implementation
│   ├── PIDController.cpp  # PID implementation
│   └── MotorController.cpp # Motor control implementation
├── platformio.ini         # Project configuration
└── README.md              # This file
```

## Getting Started

### 1. Prerequisites
- [PlatformIO](https://platformio.org/) installed
- ESP32 board support package
- USB cable for programming

### 2. Build and Upload
```bash
# Navigate to project directory
cd /path/to/project

# Build the project
pio run

# Upload to ESP32
pio run --target upload

# Monitor serial output
pio device monitor
```

### 3. Configuration
Adjust parameters in `include/Config.h`:
- PID gains (`DEFAULT_KP`, `DEFAULT_KI`, `DEFAULT_KD`)
- Motor throttle settings
- Safety limits and thresholds

## System Operation

### Startup Sequence
1. **Initialization**: System components are initialized and checked
2. **Arming**: Motors are armed with proper ESC initialization sequence
3. **Ready**: System is ready and waiting for balance control
4. **Balancing**: Active balance control using PID feedback

### Control Algorithm
1. **Sensor Reading**: MPU6050 provides accelerometer and gyroscope data
2. **Angle Calculation**: Complementary filter combines sensor data for accurate angles
3. **PID Control**: PID controller calculates correction based on desired vs actual angle
4. **Motor Control**: Differential motor speeds applied to maintain balance

## Classes and Components

### MPU6050Sensor
- Handles all IMU communication and data processing
- Implements complementary filter for angle calculation
- Provides clean interface for orientation data

### PIDController
- Configurable PID implementation with safety features
- Integral windup protection
- Output limiting and constraint checking

### MotorController
- Safe ESC control with proper initialization
- Pulse width constraint checking
- Emergency stop functionality

## Configuration Parameters

### PID Tuning
```cpp
constexpr double DEFAULT_KP = 3.55;   // Proportional gain
constexpr double DEFAULT_KI = 0.005;  // Integral gain  
constexpr double DEFAULT_KD = 2.05;   // Derivative gain
```

### Motor Settings
```cpp
constexpr uint16_t DEFAULT_THROTTLE = 1150;  // Base throttle (µs)
constexpr uint16_t MOTOR_MIN_PULSE = 1000;   // Minimum ESC pulse
constexpr uint16_t MOTOR_MAX_PULSE = 2000;   // Maximum ESC pulse
```

## Safety Considerations

⚠️ **Important Safety Notes:**
- Always remove propellers during testing and development
- Ensure adequate space for testing (minimum 3m radius)
- Have emergency stop readily available
- Check all connections before powering on
- Start with low throttle values and gradually increase

## Troubleshooting

### Common Issues

**IMU Initialization Failed**
- Check I2C connections (SDA/SCL)
- Verify power supply to MPU6050
- Check I2C address (default: 0x68)

**Motors Not Responding**
- Verify ESC connections and power
- Check PWM signal pins
- Ensure proper motor arming sequence

**Unstable Balancing**
- Tune PID parameters
- Check IMU mounting orientation
- Verify motor direction and placement

### Debug Output
Enable debug output in `Config.h` and monitor serial output at 250000 baud to see:
- System state information
- Real-time angle readings
- PID output values
- Motor status

## License

This project is open source and available under the MIT License.

## Contributing

Contributions are welcome! Please feel free to submit pull requests or create issues for bugs and feature requests.

## Author

Created for quadcopter balancing and stabilization applications.
