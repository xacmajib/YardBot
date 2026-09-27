# YardBot v0.1 Architecture

**Status:** Accepted for implementation  
**Date:** 2026-08-18  
**Target board:** NUCLEO-F446RE  
**Application language:** C++

## 1. Purpose

YardBot v0.1 is a small educational wheeled platform based on a single microcontroller. This version is intended to provide practical embedded C++ experience and establish a reliable foundation for later versions of the robot.

Primary capabilities:

- control two DC motors;
- read wheel encoders;
- drive status LEDs;
- read simple sensors;
- detect faults and stop safely;
- provide diagnostic output during development.

## 2. Out of Scope for v0.1

The following features are intentionally excluded:

- camera input and object recognition;
- mapping and route memory;
- Raspberry Pi;
- Wi-Fi, Bluetooth, and cloud reporting;
- ROS 2 and micro-ROS;
- dedicated connectivity and power controllers;
- production-grade outdoor and weatherproof construction.

These capabilities will be introduced only after basic motion control is stable.

## 3. Hardware Components

| Component | Purpose | Selection Status |
|---|---|---|
| NUCLEO-F446RE | Main controller | Selected |
| Wheeled platform | Small educational prototype | To be selected |
| 2 DC motors with encoders | Motion and feedback | To be selected |
| Motor driver | Motor power and control | Selected after the motors |
| Status LED | Indicate Boot, Idle, Running, and Fault | Onboard LED first, external later |
| Distance sensor | Obstacle detection | To be selected |
| Rain sensor | Moisture/rain detection | To be selected |
| Battery and DC/DC converters | Logic and motor power | Selected after the motors |

A motor driver must not be selected only by nominal operating voltage. It must tolerate the selected motors' stall current with an appropriate safety margin.

The motors must not be powered through the Nucleo board. The power and logic domains must use separate regulated supply paths with a common ground. The power circuit must include a fuse and a way to disconnect the motors in hardware.

## 4. High-Level Design

```mermaid
flowchart TD
    APP["SystemController<br/>robot state"] --> MOTION["MotionController<br/>speed and direction"]
    MOTION --> CONTROL["Wheel controllers<br/>encoder feedback"]
    CONTROL --> HW["Motor driver<br/>motors and encoders"]
    APP --> IO["Sensors, status LED<br/>diagnostics and safety"]
```

## 5. Software Architecture

The firmware is divided into small modules with one clear responsibility each.

| Module | Responsibility |
|---|---|
| `SystemController` | System state and state transitions |
| `MotionController` | High-level motion commands |
| `WheelSpeedController` | Maintain the speed of one wheel |
| `MotorDriver` | PWM, direction, and hardware motor disable |
| `Encoder` | Pulse counting, direction, and speed estimation |
| `SensorManager` | Sensor acquisition and validation |
| `StatusLed` | Visual system-state indication |
| `FaultManager` | Fault registration and transition to a safe state |
| `Diagnostics` | Text telemetry and debug information |
| `Stm32Platform` | Adapters between application C++ and STM32 HAL |

Application logic must not access STM32 registers or global HAL handles directly. Hardware-dependent code is isolated inside drivers and platform adapters.

## 6. Execution Model

YardBot v0.1 uses a simple architecture without an RTOS:

- the main loop processes system state, sensors, and diagnostics;
- a hardware timer defines the motor-control period;
- encoder interrupts capture only the minimum required data;
- expensive processing is not performed inside an ISR;
- the initial wheel-speed control frequency is 100 Hz and remains configurable;
- dynamic memory allocation is not used after startup.

FreeRTOS will be considered only when the event loop becomes objectively insufficient.

## 7. System States

| State | Meaning |
|---|---|
| `Boot` | Peripheral initialization and self-test |
| `Idle` | System is healthy and motors are disabled |
| `Running` | A motion command is being executed |
| `Fault` | A fault was detected and motors are disabled in hardware |

The status LED provides four visually distinct patterns:

- `Boot` — 200 ms on / 200 ms off;
- `Idle` — a 100 ms heartbeat every 2 seconds;
- `Running` — continuously on;
- `Fault` — three 100 ms flashes followed by a 1 second pause.

The exact phase sequence, transition behavior, and acceptance checks are the
normative Stage 2 specification in [roadmap.md](roadmap.md#status-led-modes).

## 8. Safety Rules

The following rules are mandatory:

1. Motors are always disabled after startup.
2. An unknown state is treated as a fault.
3. A critical fault resets PWM and disables the motor driver's enable output.
4. An overflow, invalid sensor reading, or missing control tick must not cause uncontrolled motion.
5. A watchdog must be implemented before v0.1 is complete.
6. Initial motor tests are performed with the wheels lifted off the surface.
7. A physical motor-power disconnect must be accessible during power tests.

## 9. Planned Repository Structure

```text
YardBot/
├── docs/
│   ├── architecture.md
│   └── roadmap.md
├── firmware/
│   └── motion_controller/
│       ├── app/
│       ├── control/
│       ├── drivers/
│       ├── platform/
│       ├── config/
│       └── tests/
└── README.md
```

The actual firmware directories will be created when the STM32 project is initialized. STM32Cube-generated code must be separated from application logic as far as the selected project template allows.

## 10. Direction of Future Versions

- **v0.2:** Raspberry Pi, camera, and high-level navigation;
- **v0.3:** a dedicated ESP32-S3 connectivity controller;
- **v0.4:** an optional dedicated safety and power controller.

The v0.1 motion interface will be designed so that it can later accept commands such as `SetVelocity`, `Stop`, and `EmergencyStop` from the navigation computer without rewriting low-level motor control.
