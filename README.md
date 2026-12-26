# Haptic Navigation Vest

C++17 software for a vest that helps visually impaired people avoid obstacles. It runs on a Raspberry Pi, reads a front-facing LiDAR and a motion sensor, vibrates a motor when something is within 1 metre, and sounds a buzzer when the wearer falls.

This was a five-person group project for ENG5220 Real-Time Embedded Programming at the University of Glasgow. This README describes what the code in this repository does today.

## What it does

- **Obstacle warning.** The motor vibrates continuously when the LiDAR reads 1.0 m or less, and stops when the reading goes above 1.0 m. Readings below 0.05 m or above 12 m are rejected and also stop the motor.
- **Fall detection.** The program saves the wearer's starting orientation from the accelerometer. A tilt of 60° or more from that position counts as a fall.
- **Fall alarm.** A fall stops the motor, starts the buzzer and prints a "Help needed" message to the terminal.
- **Startup check.** The buzzer and motor each pulse once, and the program checks that the LiDAR serial port exists.
- **Reconnecting.** If either sensor can't be opened or stops responding, its thread keeps trying to reopen it.

## How it works

```mermaid
flowchart LR
    L[LidarSensor<br/>thread] -->|distance| N[NavigationLogic]
    N -->|obstacle event| P[PriorityManager]
    I[IMUSensor<br/>thread] -->|fall event| P
    P -->|vibrate or stop| H[HapticController]
    P -->|fall| E[EmergencyController<br/>thread]
    H --> S1[hvest_haptic_single.sh]
    E --> S2[hvest_audio.sh]
```

Each sensor runs in its own thread and passes data on through callbacks. `PriorityManager` uses a mutex because both threads call it. Once it receives a fall, it ignores every later event, so obstacle warnings can't interrupt the alarm.

The C++ code doesn't drive the pins itself. It runs shell commands taken from environment variables, and the scripts in `scripts/` control the motor and buzzer. If a motor command isn't set, the program prints the action instead, which lets you run it without a motor connected.

## Code

| File in `src/` | What it does |
|---|---|
| `main.cpp` | Creates the modules, connects their callbacks and runs until Ctrl+C |
| `LidarSensor.cpp` | Reads 9-byte TF Mini S frames over serial at 115200 baud and checks each checksum |
| `IMUSensor.cpp` | Reads LSM6DSOX acceleration over I2C about 50 times a second and detects falls by angle |
| `NavigationLogic.cpp` | Rejects invalid distances and applies the 1 m rule |
| `PriorityManager.cpp` | Decides which event reaches the outputs, with falls first |
| `HapticController.cpp` | Turns an alert level into a motor command |
| `AudioController.cpp` | Does the same for the buzzer, but `main.cpp` only calls it at shutdown |
| `EmergencyController.cpp` | Runs the fall alarm |
| `StartupSelfTest.cpp` | Runs the startup check |

These three modules are written and compiled, but `main.cpp` doesn't use them yet:

| File in `src/` | What it is for |
|---|---|
| `BatteryMonitor.cpp` | Checks the battery level every 5 seconds and reports below 20% and below 10% |
| `SensorHealthMonitor.cpp` | Reports an error when a distance sensor stops sending data |
| `SystemAlertController.cpp` | Turns battery and sensor errors into messages and buzzer patterns |

## Build

The code needs Linux, because it uses the Linux serial and I2C interfaces.

```bash
sudo apt-get update
sudo apt-get install -y cmake build-essential gpiod i2c-tools

git clone https://github.com/akshayabhavika153/ENG5220-Real-Time-Embedded-Programming_Haptic_Navigation_Vest.git
cd ENG5220-Real-Time-Embedded-Programming_Haptic_Navigation_Vest
cmake -S . -B build
cmake --build build
```

The scripts use the `gpioset` options from libgpiod version 2.

## Run

With the sensors, motor and buzzer connected:

```bash
chmod +x scripts/*.sh
source scripts/export_hvest_env.sh
./build/bin/vest_app
```

To start it without any hardware, run only the last command. It will report that the sensors are missing and keep retrying. Press Ctrl+C to stop.

| Variable | Default | Sets |
|---|---|---|
| `HVEST_LIDAR_DEVICE` | `/dev/serial0` | LiDAR serial port |
| `HVEST_IMU_I2C_DEVICE` | `/dev/i2c-1` | I2C bus for the motion sensor |
| `HVEST_IMU_ADDR` | `0x6A` | I2C address of the motion sensor |
| `HVEST_IMU_LOG_ANGLE` | on | Set to `0` to stop printing the tilt angle |
| `HVEST_HAPTIC_BACKEND` | `drv2605l` | Motor driver: `drv2605l` or `gpio` |
| `HVEST_MOTOR_LINE` | `23` | Motor GPIO line, for the `gpio` option |
| `HVEST_BUZZER_LINE` | `18` | Buzzer GPIO line |

## Known issues

- After a fall, the program ignores new obstacles until it is restarted.
- The fall alarm doesn't turn itself off, even when the program closes. Run `./scripts/hvest_audio.sh stop` to silence it.
- Falls are judged by tilt alone, so lying down or bending far forward can trigger the alarm.
- The startup message says falls trigger at 90°. The code uses 60°.
- `run_single_hardware_mode.sh` and `run_hvest_hardware_observe.sh` look for the program in the wrong folder. Set `HVEST_APP_BIN` to the full path of `vest_app` before using them.
- There are no automated tests.

## Future work

- Connect the battery, sensor health and system alert modules in `main.cpp`.
- Add a way to clear the fall alarm and return to normal warnings.
- Add unit tests for the distance rule, fall detection and event priority.
- Control the motor and buzzer from C++ instead of shell scripts.
- Add stronger warnings as obstacles get closer, and left and right motors for direction.
- Detect stairs and drops.

## Documentation

The [`docs`](docs/Index.md) folder holds the team's planning and design notes. Some of them describe planned features, such as three motors and stair detection, that aren't in the code.

- [Project report](https://gla-my.sharepoint.com/:b:/g/personal/3129723a_student_gla_ac_uk/IQBv5vHlsm6dQ6tLBdSN29omAUG6LghDywNdJCTIIJoPhVc?e=TMYyrw)
- [Project Instagram](https://www.instagram.com/haptic_navigation_vest?igsh=eHllaTFvbmg0Ym52)

## Team

Who added each source file, from the commit history:

| Name | Files |
|---|---|
| Akshaya Bhavika Banda | `BatteryMonitor.cpp`, `SensorHealthMonitor.cpp`, `SystemAlertController.cpp`, `CMakeLists.txt` |
| Mandasmitha | `IMUSensor.cpp`, `NavigationLogic.cpp`, `StartupSelfTest.cpp`, `EmergencyController.cpp` (with Bibid) |
| Abhinav | `main.cpp`, `LidarSensor.cpp`, most of the header files, script updates |
| Harris | `HapticController.cpp`, `AudioController.cpp`, the scripts |
| Bibid | `PriorityManager.cpp`, `EmergencyController.cpp` (with Mandasmitha) |

Thanks to **Dr. Bernd Porr**, who supervised the project.

## License

[GPL-3.0](LICENSE)
