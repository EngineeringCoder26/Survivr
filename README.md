# Survivr

### Offline Survival and Navigation Device

**Current Version:** V0.1.0  
**Development Status:** Active Development  
**Platform:** ESP32-S3  
**Language:** C/C++  
**Development Environment:** PlatformIO / Arduino Framework

---

## 1. Project Overview

Survivr is an embedded survival and navigation device originally conceptualised for NUS iDEATE 2026.

The project aims to develop a compact, portable device capable of providing essential navigation and environmental information without relying on internet connectivity.

Survivr is being developed incrementally, beginning with its foundational firmware architecture and navigation mathematics before progressing towards physical sensor integration, route tracking and portable hardware development.

Beyond its intended functionality, Survivr serves as a personal engineering project through which I develop practical experience in embedded systems, software engineering, hardware integration and product development.

---

## 2. Project Objectives

- Develop an offline navigation system using GNSS positioning and orientation sensors.
- Provide intuitive directional guidance towards a selected destination.
- Monitor relevant environmental conditions.
- Implement waypoint management and route tracking.
- Develop a reliable and maintainable modular firmware architecture.
- Design a compact and portable hardware prototype.
- Apply systematic engineering practices, including automated testing, version control and technical documentation.

---

## 3. Current Development Status

### V0.1.0 — Simulated Navigation System

Survivr currently implements an end-to-end navigation system using simulated position and heading measurements.

The firmware processes simulated sensor data, calculates geographical navigation information and presents real-time directional instructions through a physical OLED display.

Although physical positioning and orientation sensors have not yet been integrated, the current release establishes the foundational navigation engine, graphical interface and application architecture required for future hardware integration.

### Implemented Features

#### Navigation Engine

- Haversine great-circle distance calculation.
- Initial geographic bearing calculation.
- Angular normalisation.
- Relative heading error calculation.
- Destination arrival detection.
- Handling of undefined bearings and heading errors.

#### Sensor Simulation

- Scripted position and heading measurements.
- Sequential simulation frame progression.
- Simulation reset functionality.
- Stable final simulation state.
- Separation of simulated sensor data from navigation processing.

#### Graphical Interface

- 128 × 64 OLED navigation interface.
- Remaining distance display.
- Geographic bearing and current heading display.
- Dynamic directional arrow.
- Relative turning instructions.
- Destination arrival confirmation.
- System uptime display.
- Three distinct display states:
  - Waiting for navigation.
  - Active navigation.
  - Destination reached.

#### Firmware Architecture

- Modular C++ firmware organisation.
- Shared navigation snapshot.
- Separation of navigation processing and graphical rendering.
- Non-blocking periodic task scheduling.
- Dirty flag-based display refresh mechanism.
- Private module-level implementation functions.
- Centralised configuration parameters.

#### Diagnostics and Reliability

- Serial startup diagnostics.
- I2C device scanning.
- OLED initialisation validation.
- Navigation calculation reporting.
- System uptime monitoring.
- Graceful handling of an unavailable OLED during startup.

---

## 4. Hardware

### Currently Integrated

| Component | Description |
|---|---|
| ESP32-S3-WROOM-1 Development Board | Primary microcontroller |
| SSD1306 OLED | 128 × 64 monochrome I2C display |
| Breadboard | Hardware prototyping |
| Jumper Wires | Electrical connections |

### Planned Hardware Integration

| Component | Intended Function |
|---|---|
| Beitian BE-280 GNSS Module | Geographic positioning |
| BNO085 IMU | Device orientation and heading estimation |
| BME280 | Temperature, humidity and atmospheric pressure |
| MicroSD Card Module | Persistent route and waypoint storage |
| Tactile Push Buttons | Physical user interaction |
| Piezo Buzzer | Audible notifications |
| Portable Power System | Standalone operation |
| Custom Enclosure | Portable hardware integration |

### Current OLED Connections

| SSD1306 Pin | ESP32-S3 Connection |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 8 |
| SCL | GPIO 9 |

**OLED I2C Address:** `0x3C`

---

## 5. Firmware Architecture

Survivr follows a modular firmware architecture in which individual modules are responsible for specific system functions.

```mermaid
flowchart TD
    A[Simulated Sensor Measurements] --> B[Navigation State Processing]
    B <--> C[Navigation Mathematics]
    B --> D[Navigation Snapshot]
    D --> E[Display Module]
    B --> F[Serial Diagnostics]
    G[System Uptime] --> E
    G --> F
    E --> H[OLED Display]
```

### Module Responsibilities

| Module | Responsibility |
|---|---|
| `main.cpp` | Application coordination, scheduling and shared state |
| `config.h` | Firmware configuration and system constants |
| `navigation.cpp` | Geographic and angular calculations |
| `navigation_state.cpp` | Navigation input processing and arrival detection |
| `simulation.cpp` | Simulated position and heading measurements |
| `display.cpp` | OLED graphics and screen rendering |
| `i2c.cpp` | I2C initialisation and device discovery |
| `diagnostics.cpp` | Serial diagnostics and system reporting |

### Repository Structure

```text
Survivr/
├── include/
│   ├── config.h
│   ├── diagnostics.h
│   ├── display.h
│   ├── i2c.h
│   ├── navigation.h
│   ├── navigation_state.h
│   └── simulation.h
├── src/
│   ├── main.cpp
│   ├── diagnostics.cpp
│   ├── display.cpp
│   ├── i2c.cpp
│   ├── navigation.cpp
│   ├── navigation_state.cpp
│   └── simulation.cpp
├── test/
│   ├── test_navigation/
│   ├── test_navigation_state/
│   └── test_simulation/
├── devlog/
├── platformio.ini
├── .gitignore
└── README.md
```

---

## 6. Navigation Mathematics

### Distance Calculation

Survivr calculates the great-circle distance between two geographic coordinates using the Haversine formula.

$$
a = \sin^2\left(\frac{\Delta\phi}{2}\right)
+ \cos(\phi_1)\cos(\phi_2)
\sin^2\left(\frac{\Delta\lambda}{2}\right)
$$

$$
d = 2R\operatorname{atan2}(\sqrt{a},\sqrt{1-a})
$$

Where:

- $\phi$ represents latitude in radians.
- $\lambda$ represents longitude in radians.
- $R$ represents the mean radius of Earth.
- $d$ represents the calculated distance in metres.

### Heading Error

The navigation engine calculates the signed angular difference between the current heading and the destination bearing.

The result is normalised to the range:

$$
[-180^\circ,180^\circ)
$$

- Positive heading error indicates a clockwise correction.
- Negative heading error indicates an anticlockwise correction.
- A heading error close to zero indicates that the device is approximately aligned with its destination.

### Graphical Directional Arrow

The OLED directional arrow is generated mathematically using a fixed seven-vertex polygon.

Each vertex undergoes a coordinate transformation based on the calculated heading error.

$$
x_{\text{screen}} = C_x + x\cos\theta + y\sin\theta
$$

$$
y_{\text{screen}} = C_y + x\sin\theta - y\cos\theta
$$

The transformation accounts for clockwise navigation angles and the inverted vertical axis of the OLED coordinate system.

The resulting coordinates are rounded to integer pixel positions, and the arrow is rendered using three filled triangles.

The original arrow geometry remains immutable, preventing cumulative rotation and rounding errors.

---

## 7. Display Refresh Mechanism

Survivr uses a dirty flag mechanism to coordinate display updates.

Navigation processing and uptime reporting operate independently. Whenever either subsystem produces an update, the display is marked as requiring a refresh.

```mermaid
flowchart TD
    A[Main Loop] --> B[Update Navigation]
    B --> C[Update Uptime]
    C --> D{Display Dirty?}
    D -->|Yes| E[Render Latest Application State]
    E --> F[Transfer Framebuffer]
    F --> G[Clear Dirty Flag]
    G --> A
    D -->|No| A
```

This approach:

- Decouples navigation processing from graphical rendering.
- Prevents delayed navigation updates caused by independently scheduled timers.
- Avoids unnecessary continuous framebuffer transfers.
- Allows multiple refresh requests to be combined into a single rendering operation.

---

## 8. Testing and Validation

Survivr uses the Unity testing framework through PlatformIO's native development environment.

### Automated Unit Tests

| Test Suite | Tests | Status |
|---|---:|---|
| Navigation Mathematics | 6 | Passed |
| Navigation State Processing | 6 | Passed |
| Sensor Simulation | 6 | Passed |
| **Total** | **18** | **Passed** |

### System Regression Testing

All 17 planned regression checks for V0.1.0 passed.

Testing covered:

- Firmware compilation and upload.
- Serial diagnostics.
- I2C communication.
- Navigation calculations.
- Graphical arrow orientation.
- Turning instructions.
- Arrival screen behaviour.
- Simulation stability.
- Display refresh scheduling.
- OLED disconnection during startup.
- Recovery following OLED reconnection and restart.
- Continuous operation for at least five minutes.

Graphical rendering and hardware behaviour were verified manually using the physical OLED and ESP32-S3 development board.

---

## 9. Development Environment

### Requirements

- Visual Studio Code
- PlatformIO IDE
- ESP32-S3 development board
- Adafruit GFX Library
- Adafruit SSD1306 Library
- Native C++ compiler for automated testing

### Clone the Repository

```bash
git clone https://github.com/EngineeringCoder26/Survivr.git
cd Survivr
```

### Build Firmware

```bash
pio run -e esp32-s3-devkitc-1
```

### Upload Firmware

```bash
pio run -e esp32-s3-devkitc-1 -t upload
```

### Open Serial Monitor

```bash
pio device monitor -b 115200
```

### Run Automated Tests

```bash
pio test -e native
```

---

## 10. Development Roadmap

| Version | Milestone | Status |
|---|---|---|
| V0.0.1 | System diagnostics and uptime monitoring | Complete |
| V0.0.2 | OLED display integration | Complete |
| V0.0.3 | Modular firmware architecture | Complete |
| V0.0.4 | Navigation mathematics engine | Complete |
| V0.1.0 | Complete simulated navigation system | Complete |
| V0.2.0 | Physical GNSS and orientation sensor integration | Planned |
| V0.3.0 | Route tracking and waypoint management | Planned |
| V1.0.0 | Portable survival navigation prototype | Planned |

The roadmap is subject to revision based on hardware testing, technical constraints and development progress.

---

## 11. Known Limitations

- Navigation currently relies on simulated sensor measurements.
- The destination is hardcoded into the firmware.
- Arrival detection uses a fixed five-metre threshold.
- Real-world positioning accuracy has not been evaluated.
- Magnetic heading and geographic bearing reconciliation have not been implemented.
- Graphical transformation functions are not yet covered by automated unit tests.
- Display formatting is not fully adaptive to large numerical values.
- Persistent route storage has not been implemented.
- Portable power management and enclosure development remain incomplete.
- Long-duration reliability and outdoor field testing have not been conducted.

Survivr remains an experimental engineering prototype and should not be relied upon as a primary emergency or wilderness navigation device.

---

## 12. Development Journal

The development process is documented through a series of technical journals covering implementation decisions, mathematical concepts, engineering challenges, testing and personal reflections.

- Day 001 — Foundational Firmware and OLED Integration
- Day 002 — Modular Architecture and Navigation Mathematics
- Day 003 — Navigation State Processing and Sensor Simulation
- Day 004 — Dynamic Graphical Navigation and V0.1.0

See the [development journal directory](devlog/) for detailed documentation.

---

## 13. Development Approach

Survivr is developed as a self-directed engineering learning project.

AI-assisted mentorship is used to support conceptual learning, architectural discussions, debugging and code reviews. The project emphasises understanding technical decisions, implementing firmware, conducting physical hardware tests and developing practical engineering competency.

The objective is not simply to produce a functioning device, but to build the knowledge and engineering judgement required to develop increasingly complex embedded systems.

---

## 14. Project Origin

Originally conceptualised for NUS iDEATE 2026.

Developed as an ongoing personal embedded systems and engineering portfolio project.