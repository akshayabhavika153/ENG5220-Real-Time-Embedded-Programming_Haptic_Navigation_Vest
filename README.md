# Haptic Navigation Vest — Real-Time Wearable Obstacle Detection

This GitHub repository contains a real-time embedded systems project for the ENG5220 course at the University of Glasgow. The Haptic Navigation Vest is designed to help visually impaired individuals navigate safely using LiDAR-based obstacle detection, IMU-based fall detection, and haptic (vibration) + audio feedback.

## Table of Contents

- [Features](#features)
- [Building](#building)
- [Documentation](#Documentation)
- [Classes Within this GitHub](#classes-within-this-github)
- [User Case UML Diagram](#user-case-uml-diagram)
- [Circuit Diagram](#circuit-diagram)
- [Latency](#latency)
- [Acknowledgements](#acknowledgements)
- [Authors & Contributions](#authors-and-contributions)
- [License](#license)
- [Future Work](#future-work)
- [Instagram](#Instagram)
- [Hardware](#Hardware)
- [Report](#Report)

## Features

- **Obstacle Detection** — A front-facing LiDAR measures the distance ahead. Anything at 1 m or closer triggers a warning.
- **Fall Detection** — The IMU compares the wearer's tilt with their starting position. A change of 60° or more counts as a fall.
- **Haptic Feedback** — One vibration motor runs continuously while an obstacle is within 1 m and stops when the path is clear.
- **Audio Alerts** — A buzzer pulses once at startup and sounds continuously after a fall.



### Cloning

```bash
git clone --recursive https://github.com/akshayabhavika153/ENG5220-Real-Time-Embedded-Programming_Haptic_Navigation_Vest.git
```

If submodules do not download:

```bash
git submodule update --init --recursive
```

### Libraries

```bash
sudo apt-get update
sudo apt-get install -y cmake g++ make gpiod i2c-tools
```

## Building

```bash
mkdir build && cd build
cmake ..
make
```

### Running

From the main project folder, with the hardware connected:

```bash
chmod +x scripts/*.sh
source scripts/export_hvest_env.sh
./build/bin/vest_app
```

Press Ctrl+C to stop. If the buzzer is still sounding after a fall alert, run `./scripts/hvest_audio.sh stop`. The scripts need libgpiod version 2.

## Documentation
Full project documentation can be found in the `/docs` folder:

- Project_overview
- Problem_statement
- Requirement
- System_Architecture
- Hardware_design
- Sesnor_selection
- Realtime_software_design
- Algorithm
- Testing_plan
- Risk_safety_ethics
- deomo_script
- progress_log
 

## Classes Within this GitHub

### /src/main

The main.cpp file acts as the central entry point of the system, responsible for initialising all modules and starting the program. It sets up components such as sensors, navigation logic, and event handlers, ensuring they are correctly connected. It then runs the main execution loop, allowing the system to operate continuously and respond to real-time events.

### /src/LidarSensor

Serial (UART) driver for the TF Mini S LiDAR, running at 115200 baud. It reads 9-byte frames in a background thread, verifies each checksum, converts the distance to metres and passes it on through a callback. If the port fails, it keeps trying to reconnect.

### /src/IMUSensor

I2C driver for the LSM6DSOX IMU. It reads the accelerometer about 50 times a second in its own thread, stores the first stable orientation as a reference, and reports a fall when the tilt changes by 60° or more.

### /src/HapticController

Controls one vibration motor. It turns the alert level into a stop, slow, fast or continuous pattern and runs the matching script in `/scripts`, which drives the motor through a DRV2605L driver or a GPIO pin. The navigation logic currently uses only stop and continuous.

### /src/audioControler

Turns alert levels into buzzer patterns using the script in `/scripts`, which drives the buzzer through a GPIO pin. The main program calls it only at shutdown. The startup and fall sounds come from StartupSelfTest and EmergencyController.

### /src/BatteryMonitor

Checks the battery percentage every 5 seconds and reports a low battery below 20% and a critical battery below 10%. This module is written but not yet connected in main.cpp.

### /src/EmergencyController

The emergency controller manages critical situations such as fall detection by prioritising high-risk events over normal operation. It overrides other system functions to ensure immediate response when an emergency is detected. This ensures user safety by triggering alerts and maintaining control during critical conditions.

### /src/NavigationLogic

Checks each LiDAR distance. Readings below 0.05 m or above 12 m are rejected and stop the motor. Readings of 1 m or less raise a critical alert, and anything further away clears it.

### /src/ProrityManager

The Priority Manager handles incoming events by assigning and comparing their priority levels. It ensures that critical events, such as emergencies, override normal system operations. This allows the system to respond quickly and appropriately to the most important situations.

### /src/SensorHealth 

Watches the time of the last distance reading and reports an error if a sensor stops sending data. This module is written but not yet connected in main.cpp.

## Include
The include.txt file lists all required header files and dependencies used in the project. It helps organise and document which components are needed for successful compilation. This ensures consistency and simplifies project setup.

### IMUSensor.hpp
The IMUSensor.hpp file defines the interface for interacting with the IMU (Inertial Measurement Unit) sensor. It provides methods to read motion and orientation data such as acceleration and angular movement. This allows the system to detect motion-related events and support features like fall detection.

### NavigationLogic.hpp
The NavigationLogic.hpp file declares the functions and structures used for processing sensor data and determining navigation decisions. It defines how obstacle distances and directions are interpreted into alert levels or actions. This serves as the core interface for the navigation system.

### PriorityManager.hpp
The PriorityManager.hpp file defines the interface for managing event priorities within the system. It includes declarations for handling events and ensuring that critical situations override normal operations. This helps maintain proper control flow in real-time conditions.


## User Case UML Diagram

The system starts, runs its startup check and opens the LiDAR and IMU. The LiDAR thread reads distance while the IMU thread reads motion. Obstacles within 1 m turn on the motor, and a fall turns on the buzzer. The diagram shows the original design.

<img width="422" height="591" alt="image" src="https://github.com/user-attachments/assets/e83d11a8-f06c-4686-8f68-3b39aee1df9d" />


## Circuit Diagram

In the current code, the LiDAR uses the serial port (`/dev/serial0`), the IMU uses I2C (address `0x6A`), the motor uses a DRV2605L driver on I2C (address `0x5A`), and the buzzer uses GPIO 18. The Raspberry Pi is the central controller. The diagram shows the original design with three motors.
<img width="992" height="780" alt="image" src="https://github.com/user-attachments/assets/4051f633-49ef-4d8f-8730-274825d0f278" />



## Latency

### LiDAR Sensor

The driver blocks on the serial port and handles each frame as soon as it arrives, so there is no fixed polling delay in the code.

### IMU Sensor

The sensor samples at 104 Hz, and the program reads it about every 20 ms. Each read is 6 bytes over I2C.

### End-to-End

Obstacle decisions run directly in the LiDAR callback, so the motor command is sent as soon as a reading crosses 1 m. The design target is under 100 ms from sensing to vibration. This has not been measured in the repository.

## Acknowledgements

We would like to thank **Dr. Bernd Porr** for supervising this project as part of the ENG5220 Real-Time Embedded Programming course at the University of Glasgow.

## Authors

- Akshaya Bhavika Banda
- Mandasmitha
- Bibid
- Harris
- Abhinav

## License

This project is licensed under the [GPL-3.0 License](LICENSE).

## Future Work

- Refine sensor fusion to reduce false-positive fall detections.
- Add PWM-based vibration intensity control instead of simple on/off.
- Design a custom PCB to replace the breadboard wiring.
- Investigate adding a second LiDAR sensor for wider field of view.

## Instagram
- ID: https://www.instagram.com/haptic_navigation_vest?igsh=eHllaTFvbmg0Ym52
<img width="1080" height="1698" alt="image" src="https://github.com/user-attachments/assets/1c67158d-078b-46ac-b1e1-e715feacddff" />



## Hardware
- 3D print Design
  <img width="828" height="756" alt="image" src="https://github.com/user-attachments/assets/aba070f3-3b38-480b-b59f-223845835edd" />
  <img width="542" height="673" alt="image" src="https://github.com/user-attachments/assets/bb839c46-a518-453b-839f-be27412cf5ca" />
  <img width="634" height="632" alt="image" src="https://github.com/user-attachments/assets/e813a9bb-acf4-490c-8ee5-431d7d8d413c" />
  <img width="600" height="561" alt="image" src="https://github.com/user-attachments/assets/8331bc33-bdc9-4d1f-9dd5-e9684b8116a5" />
  <img width="1313" height="1600" alt="image" src="https://github.com/user-attachments/assets/ce754cb7-be61-4f32-b373-d64355b8d3a3" />
<img width="851" height="1024" alt="image" src="https://github.com/user-attachments/assets/fd9aba68-7edd-4667-8b8f-94327494d51f" />




## Report
https://gla-my.sharepoint.com/:b:/g/personal/3129723a_student_gla_ac_uk/IQBv5vHlsm6dQ6tLBdSN29omAUG6LghDywNdJCTIIJoPhVc?e=TMYyrw




