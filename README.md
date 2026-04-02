# AgriNode - RTOS-Based Hydroponics Telemetry & Control System

![Firmware](https://img.shields.io/badge/Firmware-C%2B%2B%20%7C%20FreeRTOS-green)
![Tools](https://img.shields.io/badge/Tools-C%23%20%7C%20Bash-purple)

AgriNode is an embedded systems project designed for real-time control, telemetry, and monitoring of hydroponic vertical farming systems. 

This project demonstrates a highly modular, production-ready embedded architecture.

## 🏗️ System Architecture

### 1. Embedded Firmware (C++ / FreeRTOS)
The core controller runs on an STM32 microcontroller (or similar ARM Cortex-M) utilizing FreeRTOS for deterministic real-time execution.
* **Finite State Machine (FSM):** Implements the State Design Pattern to safely manage system states (`Idle`, `Dosing`, `Irrigation`, `Fault`).
* **Event-Driven Architecture:** Utilizes an Observer Pattern-based `EventBus` with FreeRTOS queues for thread-safe, decoupled inter-task communication.
* **Hardware Abstraction:** Modular sensor tasks for I2C data acquisition (pH, EC, Temperature).

### 2. Desktop Telemetry Tooling (C#)
* A C# TCP client designed to connect to the edge gateway, deserialize JSON telemetry streams, and trigger desktop-level events for monitoring.

### 3. CI/CD & Build Scripts (Bash)
* Automated build and deployment scripts using `CMake`, `Ninja`, and `OpenOCD` for seamless compilation and hardware flashing.

## 📂 Repository Structure

\`\`\`text
.
├── firmware/                           # Embedded C++/C# source code
│   ├── src/fsm/SystemController.cpp    # FSM State Pattern implementation
│   ├── src/events/EventBus.h           # Thread-safe Event Bus (Observer Pattern)
│   ├── src/tasks/SensorTask.cpp        # FreeRTOS sensor acquisition task
│   ├── tools/AgriMonitor/              # C# TCP Telemetry Client
│   └── scripts/build_and_flash.sh      # Bash script for CMake/OpenOCD
└── README.md
\`\`\`

## 🚀 Getting Started

### Building the Firmware
Navigate to the firmware scripts directory and run the build script (requires ARM GCC toolchain, CMake, and Ninja):
\`\`\`bash
cd firmware/scripts
./build_and_flash.sh --clean
\`\`\`
To flash to a connected STM32 board via ST-Link:
\`\`\`bash
./build_and_flash.sh --clean --flash
\`\`\`

## 🛡️ License
This project is open-source and available under the MIT License.
