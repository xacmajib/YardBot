# YardBot

YardBot is a learning project for building an autonomous outdoor robot. The project will evolve incrementally: from controlling a small wheeled platform with an STM32 to computer vision, navigation, and network telemetry.

## Current Version: YardBot v0.1

The first version uses only a **NUCLEO-F446RE** and focuses on embedded C++ fundamentals:

- controlling two DC motors;
- reading wheel encoders;
- driving status LEDs;
- integrating simple sensors;
- fault diagnostics;
- fail-safe stopping.

A camera, Raspberry Pi, Wi-Fi, ROS 2, and additional controllers are intentionally excluded from v0.1. They will be introduced after the motion-control foundation is stable.

## Documentation

- [YardBot v0.1 Architecture](docs/architecture.md)
- [YardBot v0.1 Development Roadmap](docs/roadmap.md)
- [Microcontroller Learning Guides](docs/learning/README.md)

## Current Status

The v0.1 architecture and development roadmap are defined. The next step is to select a small wheeled platform, motors with encoders, and a motor driver sized for those motors.

## Planned Versions

- **v0.2:** Raspberry Pi, camera, and high-level navigation;
- **v0.3:** a dedicated ESP32-S3 connectivity controller;
- **v0.4:** an optional dedicated safety and power controller.

## Presentation Website

The interactive project presentation is available in [website/](website/README.md), including local preview instructions and a link to the hosted preview.
