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
- [Microcontroller Learning Guides](docs/learning/README.md)
- [Current project status and implementation handoff](docs/project_status.md)
- [Architecture Decision Records](docs/decisions/README.md)
- [AI collaboration instructions](AGENTS.md)

## Current Status

See [project status](docs/project_status.md) for current implementation progress, verification evidence, open decisions and the next task. The hardware guide documents the selected mechanical and electrical baseline; purchasing gates and physical validation remain open.

## Planned Versions

- **v0.2:** Raspberry Pi, camera, and high-level navigation;
- **v0.3:** a dedicated ESP32-S3 connectivity controller;
- **v0.4:** an optional dedicated safety and power controller.

## Presentation Website

The interactive project presentation is available in [website/](website/README.md), including local preview instructions and a link to the hosted preview.
