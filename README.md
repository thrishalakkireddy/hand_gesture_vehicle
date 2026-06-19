# ESP32 Gesture Controlled Vehicle

A real-time gesture-controlled robotic vehicle developed using dual ESP32 microcontrollers, ADXL345 accelerometer, Bluetooth Serial communication, and PWM motor control.

The system captures hand tilt gestures using an accelerometer and wirelessly transmits motion commands to a robotic vehicle for directional movement control.

---

## Project Overview

This project demonstrates:

- Embedded systems development using ESP32
- Wireless Bluetooth communication
- Accelerometer interfacing using I2C
- Real-time pitch and roll computation
- PWM-based motor speed control
- Gesture-based robotic navigation

The transmitter ESP32 reads accelerometer values from the ADXL345 sensor and computes pitch and roll angles. These values are sent wirelessly over Bluetooth to the receiver ESP32 mounted on the vehicle.

The receiver interprets the incoming data and controls motor movement accordingly.

---

## Features

- Real-time gesture-controlled navigation
- Wireless communication using Bluetooth Serial (SPP)
- Forward, backward, left, right, and stop movement
- PWM motor speed control using ESP32 LEDC channels
- Accelerometer-based tilt sensing
- Dual ESP32 architecture
- Serial monitor debugging support

---

## Hardware Components

### Transmitter Unit
- ESP32
- ADXL345 Accelerometer
- Battery Supply

### Receiver Unit
- ESP32
- L298N Motor Driver
- DC Motors
- Robotic Chassis
- Battery Pack

---

## Software and Technologies

- Embedded C / Arduino Framework
- ESP32 Bluetooth Serial
- I2C Communication
- PWM Motor Control
- Sensor Interfacing
- Real-Time Embedded Systems

---

## Working Principle

### Transmitter ESP32
1. Reads acceleration data from ADXL345 sensor
2. Calculates pitch and roll angles
3. Sends values over Bluetooth Serial

### Receiver ESP32
1. Receives pitch and roll data
2. Compares values with threshold limits
3. Controls motor direction using L298N driver

---

## Motion Control Logic

| Gesture Direction | Vehicle Action |
|------------------|----------------|
| Tilt Forward | Move Forward |
| Tilt Backward | Move Backward |
| Tilt Right | Turn Right |
| Tilt Left | Turn Left |
| Neutral Position | Stop |

---

## File Structure

```text
ESP32-Gesture-Controlled-Vehicle/
│
├── transmitter/
│   └── esp32_master_adxl345.ino
│
├── receiver/
│   └── esp32_car_receiver.ino
│
├── images/
│
└── README.md
```

---

## Key Functionalities Implemented

### Transmitter Side
- ADXL345 initialization
- I2C sensor communication
- Pitch and roll angle calculation
- Bluetooth master mode communication
- Real-time sensor data transmission

### Receiver Side
- Bluetooth slave communication
- PWM speed control
- Motor direction control
- Command-based navigation logic

---

## Applications

- Gesture-controlled robotics
- Wireless robotic systems
- Embedded control systems
- Educational robotics projects
- Automotive-style control demonstrations
- IoT and embedded learning platforms

---

## Future Improvements

- Obstacle detection integration
- Wi-Fi based remote control
- Mobile app interface
- PID-based motion control
- Sensor fusion using gyroscope
- Autonomous navigation support

---

## Author

**LakkiReddy Thrisha**

Electronics and Communication Engineering  
Embedded Systems | IoT | Firmware Development | PCB Design
