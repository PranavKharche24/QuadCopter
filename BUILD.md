# Alternative Build Instructions

If PlatformIO is not available, you can use Arduino IDE with these steps:

## Arduino IDE Setup

1. **Install ESP32 Board Support**
   - Open Arduino IDE
   - Go to File → Preferences
   - Add to Additional Board Manager URLs: 
     `https://dl.espressif.com/dl/package_esp32_index.json`
   - Go to Tools → Board → Board Manager
   - Search for "ESP32" and install

2. **Install Required Libraries**
   - Go to Sketch → Include Library → Manage Libraries
   - Install:
     - "Wire" (usually pre-installed)
     - "Servo" (usually pre-installed)
     - "Adafruit MPU6050" 
     - "Adafruit Unified Sensor"

3. **Project Setup for Arduino IDE**
   - Create a new sketch named "QuadcopterBalancing"
   - Copy all `.h` files from `include/` to the same directory as the sketch
   - Copy all `.cpp` files from `src/` to the same directory as the sketch
   - Rename `main.cpp` to `QuadcopterBalancing.ino`
   - Remove the `#include <Arduino.h>` line from the .ino file

4. **Board Configuration**
   - Select Board: "ESP32 Dev Module" or "ESP32-WROOM-DA Module"
   - Select Port: Your ESP32 COM port
   - Upload Speed: 921600
   - CPU Frequency: 240MHz
   - Flash Size: 4MB

## Build Settings for PlatformIO

The current `platformio.ini` is configured with:
- C++17 standard
- Comprehensive warning flags
- Serial monitor at 250000 baud
- Required libraries auto-installed

## Quick Verification

To verify the conversion was successful, check that:
- All header files are in `include/` directory
- All implementation files are in `src/` directory  
- `main.cpp` contains the main application logic
- Each class is properly separated into .h and .cpp files
- No Arduino-specific code remains in the C++ files
