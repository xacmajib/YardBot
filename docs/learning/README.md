# Microcontroller Learning Guides

These notes introduce the hardware inside a microcontroller using YardBot v0.1 as the practical context. Read them alongside the [architecture](../architecture.md) and [roadmap](../roadmap.md). No previous register-level programming experience is assumed; basic variables, functions, voltage, and digital signals are useful prerequisites.

## Topics

| Guide | Main question | YardBot use |
|---|---|---|
| [Flash memory](flash-memory.md) | Where does the program live when power is off? | Firmware and saved configuration |
| [RAM](ram.md) | Where does the running program keep its working data? | State, buffers, and control calculations |
| [Buses](buses.md) | How do the CPU, memory, and peripherals exchange data? | Register access and DMA |
| [Timers](timers.md) | How does hardware measure and generate timing? | PWM, encoders, and control ticks |
| [Communication peripherals](communication-peripherals.md) | How does the MCU exchange digital messages? | UART diagnostics and SPI/I²C sensors |
| [UART](uart.md) | How do timed electrical bits become a stream of bytes? | Diagnostic console, buffering, and command parsing |
| [I²C](i2c.md) | How do addressed sensors share two signal wires? | Sensor transactions, pull-ups, and bounded error handling |
| [Analog peripherals](analog-peripherals.md) | How do voltages become numbers and back again? | Sensor and battery measurements |
| [Interrupt controller](interrupt-controller.md) | How does the CPU respond to hardware events? | Timely control and acquisition |
| [Clock-control hardware](clock-control-hardware.md) | What determines how fast hardware runs? | Peripheral timing and initialization |
| [Watchdogs and system peripherals](watchdogs-and-system-peripherals.md) | How does the system detect trouble and recover? | Fault handling and safe restart |

For a first pass, read Flash, RAM, buses, clocks, timers, interrupts, communications, analog, then watchdogs. Each guide includes an exercise and questions to check understanding. Hardware exercises are planned learning activities, not reports of completed tests. Start with the Nucleo alone; keep motor power disconnected during these introductory experiments.

For deeper communication study, read the overview, then UART, then I²C. The dedicated guides include theory, examples, Q&A, and self-check exercises. Complete the first UART terminal exercise before adding a real I²C sensor.

## How to use the hardware documentation

General explanations apply to many MCUs. Exact registers, pin assignments, clock limits, and electrical limits depend on the specific device and board.

- [STM32F446RE product page](https://www.st.com/en/microcontrollers-microprocessors/stm32f446re.html): device capabilities and datasheet. This MCU has 512 KB Flash and 128 KB SRAM, with a Cortex-M4 core rated up to 180 MHz. The maximum rating is not necessarily the configured clock.
- [STM32F446 documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f446/documentation.html): obtain **RM0390**, the peripheral reference manual, and the relevant errata.
- The device datasheet describes pin alternate functions and electrical limits; the NUCLEO-F446RE board schematic describes actual routing and fitted components. A peripheral existing in the MCU does not mean every signal is available on a board connector.

Keep hardware configuration inside `Stm32Platform` and drivers, as required by the architecture. Examples here explain behavior rather than providing a complete firmware implementation.
