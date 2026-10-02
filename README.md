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
- [YardBot v0.1 Hardware Foundation](docs/hardware.md)
- [YardBot v0.1 Development Roadmap](docs/roadmap.md)
- [Flashing Firmware to the NUCLEO-F446RE](docs/flashing.md)
- [Debugging the C++ Firmware](docs/debugging.md)
- [Reading Diagnostics through the COM Port](docs/serial-console.md)
- [Microcontroller Learning Guides](docs/learning/README.md)

## Current Status

The C++ firmware foundation is working on the NUCLEO-F446RE: building without warnings, flashing through ST-LINK, debugging, Boot/Idle LED indication, and UART startup diagnostics have been verified during development. See the build and flashing guide, debugging guide, and COM-port instructions above to reproduce these checks. Story [#2](https://github.com/xacmajib/YardBot/issues/2) covers this foundation; Story [#3](https://github.com/xacmajib/YardBot/issues/3) covers the remaining state-machine behavior and validation.

The v0.1 architecture, development roadmap, and researched hardware baseline are documented. The hardware guide selects a small two-wheel plate chassis, encoder motors, drivers, and sensors, with preliminary power wiring and a NUCLEO-F446RE pin map. Purchasing gates, a proposed motor-power architecture refinement, and motor/sensor hardware validation remain open; compatibility of those components has not yet been bench-verified.

## Planned Versions

- **v0.2:** Raspberry Pi, camera, and high-level navigation;
- **v0.3:** a dedicated ESP32-S3 connectivity controller;
- **v0.4:** an optional dedicated safety and power controller.

## Presentation Website

The interactive project presentation is available in [website/](website/README.md), including local preview instructions and a link to the hosted preview.
