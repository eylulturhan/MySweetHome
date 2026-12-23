# My Smart Home (MSH)

## Project Overview

My Smart Home (MSH) is a console-based smart home
management simulation developed in C++98 for the
CENG 464 – Design Patterns with C++ course at
OSTIM Technical University.

The project demonstrates the practical application
of object-oriented programming, SOLID principles,
design patterns, modular software architecture,
and software testing.

## Main Features

- Smart home device management
- Light, camera, and television configuration
- Smoke and gas detector management
- Central alarm and music system
- Device configuration cloning
- Third-party device compatibility
- Home mode management
- System state history and restoration
- Camera motion detection
- Smoke and gas emergency responses
- Device failure simulation
- Configurable notification strategies
- Persistent logging with timestamps
- Interactive console-based user interface

## Design Patterns

| Design Pattern | Purpose |
|---|---|
| Factory Method | Device creation |
| Abstract Factory | Smoke and gas detector families |
| Prototype | Device configuration cloning |
| Singleton | Central alarm management |
| Adapter | Third-party light compatibility |
| Strategy | Home modes and notification strategies |
| Memento | System state history and restoration |
| Observer | Device event handling |
| Chain of Responsibility | Emergency response |
| Facade | Centralized subsystem integration |

## Project Architecture

The project consists of five main modules:

| Module | Responsibility |
|---|---|
| Device Management | Device creation and lifecycle management |
| Device Configuration | Detector families, cloning and adaptation |
| Mode and State Management | Operating modes and state history |
| Security and Notification | Security events and emergency responses |
| Core Integration | Facade, logging and console interface |

## Project Structure

```text
MySweetHome/
├── devices/
├── configuration/
├── modes/
├── security/
├── core/
├── tests/
├── main.cpp
├── CMakeLists.txt
├── .gitignore
└── README.md
```

## Supported Devices

- Standard Light
- Smart Light
- Chinese Light (Adapter)
- Standard Camera
- Night Vision Camera
- Samsung Television
- LG Television
- Smoke Detector
- Gas Detector
- Music System
- Central Alarm

## Home Operating Modes

| Device | Normal | Evening | Party | Cinema |
|---|---|---|---|---|
| Lights | ON | OFF | ON | OFF |
| Televisions | OFF | OFF | OFF | ON |
| Music System | OFF | OFF | ON | OFF |
| Cameras | ON | ON | ON | ON |
| Smoke Detectors | ON | ON | ON | ON |
| Gas Detectors | ON | ON | ON | ON |

## System States

- Normal
- High Performance
- Low Power
- Sleep
- Press P in the Change State menu to restore the previous state.
- Press F in the Change State menu to restore the next state, if available.

The Memento Pattern enables previous and next
state restoration without changing the current
home operating mode.

## Security and Emergency Responses

### Camera Motion Detection

When security is enabled:

1. Motion is detected.
2. The central alarm is activated for five seconds.
3. Security lights are turned on.
4. The system waits for five seconds.
5. A police call is simulated.

### Smoke and Gas Detection

1. The central alarm is activated for ten seconds.
2. The user can acknowledge the emergency.
3. If no acknowledgement is received, lights blink
   at one-second intervals.
4. If the blinking stage is not acknowledged,
   a fire station call is simulated.

### Device Failure

A failed device becomes inactive.

The following notification strategies are supported:

- SMS Notification
- Alarm Notification
- Log Notification
- No Notification

All emergency calls and notifications are simulations.

## Technologies and Tools

- C++98
- Object-Oriented Programming
- CMake
- Ninja
- GCC / MinGW-w64
- Git and GitHub
- Visual Studio Code
- CTest
- Windows

## Build Instructions

### Prerequisites

- C++ compiler with C++98 support
- CMake 3.16 or newer
- Ninja build system
- Windows operating system

### Clone the Repository

```powershell
git clone https://github.com/eylulturhan/MySweetHome.git
cd MySweetHome
```

### Configure and Build

```powershell
cmake -S . -B build -G Ninja
cmake --build build
```

### Run the Application

```powershell
.\build\core\MySweetHome.exe
```

## Independent Module Builds

Each module provides its own CMake configuration.

```powershell
cmake -S devices -B build/standalone-devices -G Ninja
cmake --build build/standalone-devices

cmake -S configuration -B build/standalone-configuration -G Ninja
cmake --build build/standalone-configuration

cmake -S modes -B build/standalone-modes -G Ninja
cmake --build build/standalone-modes

cmake -S security -B build/standalone-security -G Ninja
cmake --build build/standalone-security

cmake -S core -B build/standalone-core -G Ninja
cmake --build build/standalone-core
```

## Automated Testing

The project contains 13 automated tests:

1. DeviceManagementTest
2. DetectorFactoryTest
3. PrototypeTest
4. AdapterTest
5. ModeManagementTest
6. StateManagementTest
7. SingletonTest
8. ObserverTest
9. NotificationTest
10. SecuritySystemTest
11. DetectionSystemTest
12. LoggerTest
13. FacadeIntegrationTest

Run all automated tests:

```powershell
ctest --test-dir build --output-on-failure
```

### Test Results

- Total automated tests: 13
- Passed: 13
- Failed: 0
- Success rate: 100%

Additional interactive tests were performed for
timed acknowledgement, emergency responses,
device failure, and the final integration scenario.

## Logging

System operations are recorded in:

```text
MySweetHome.log
```

The logger preserves previous session records and
includes timestamps for system startup, shutdown,
device operations, mode changes, state restoration,
security events, and emergency responses.

## Git Branch Structure

- main
- feature/devices
- feature/configuration
- feature/modes
- feature/security
- feature/core

All five feature branches have been integrated
into the main branch.

## Project Status

- [x] Device Management
- [x] Device Configuration
- [x] Mode and State Management
- [x] Security and Notification
- [x] Core Integration
- [x] Design Pattern Implementation
- [x] Independent Build Systems
- [x] Automated Testing
- [x] Final Integration Testing
- [x] Git Branch Integration

## Academic Information

- University: OSTIM Technical University
- Department: Computer Engineering
- Course: CENG 464 – Design Patterns with C++
- Academic Year: 2026–2027
- Semester: Fall
- Project: My Sweet Home (MSH)

## Disclaimer

This project was developed for educational purposes.
All smart home operations, emergency calls and
notifications are simulated.
