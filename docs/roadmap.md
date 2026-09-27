# YardBot v0.1 Development Roadmap

The roadmap is organized so that each stage produces an independently verifiable result while also providing practical embedded C++ experience.

## Final Goal of v0.1

The small two-wheel platform must:

- start safely in the `Idle` state;
- control the speed and direction of two motors;
- measure motion using wheel encoders;
- execute simple motion commands;
- indicate its state through an LED;
- read a distance sensor and a rain sensor;
- stop when an obstacle or critical fault is detected;
- provide diagnostic telemetry;
- return from a reset only in a safe state.

## Stage 0 — Select the Hardware Foundation

### Tasks

- select a small two-wheel chassis;
- select DC motors with quadrature encoders;
- determine the motors' nominal voltage, operating current, and stall current;
- select a suitable motor driver;
- select a distance sensor;
- select a rain sensor;
- define the battery and power converters;
- prepare a preliminary wiring diagram.

### Result

A document containing the component list, power characteristics, and pin mapping.

### Learning Topics

- voltage, current, and power;
- 3.3 V GPIO logic levels;
- logic and motor power domains;
- PWM, encoder input, ADC, UART, and I²C roles.

## Stage 1 — Prepare the Project and Tooling

### Tasks

- install STM32CubeIDE;
- create a project for NUCLEO-F446RE;
- configure C++ compilation;
- build and flash a minimal application;
- start a debug session through the onboard ST-LINK;
- verify breakpoints and register inspection;
- configure basic diagnostic output.

### Result

The board can be flashed from the project, the onboard LED blinks, and the debugger stops at a breakpoint.

### Learning Topics

- STM32 project structure;
- startup code and initialization;
- Flash and RAM;
- compilation, linking, and flashing;
- basic debugger operation.

## Stage 2 — System States and Status LED

### Tasks

- implement the `Boot`, `Idle`, `Running`, and `Fault` states;
- implement the status LED modes defined below without blocking delays;
- add the `Boot → Idle` transition;
- add a test transition into `Fault`;
- prevent motor activation outside the `Running` state.

### Status LED Modes

The onboard LD2 LED on PA5 is active high. The following timings are the
required Stage 2 behavior, not illustrative values:

| System state | LED pattern | Repeating period |
|---|---|---|
| `Boot` | 200 ms on, then 200 ms off | 400 ms |
| `Idle` | 100 ms on, then 1,900 ms off | 2,000 ms |
| `Running` | Continuously on | Not applicable |
| `Fault` | Three short flashes: 100 ms on / 100 ms off, 100 ms on / 100 ms off, 100 ms on / 1,000 ms off | 1,500 ms |

Each mode starts at the beginning of its pattern when the system enters the
corresponding state. Therefore `Boot`, `Idle`, and `Fault` turn the LED on
immediately on entry, while `Running` turns it on and keeps it on. Reapplying
the current state must not restart its pattern.

`StatusLed::update()` must return immediately and must not call `HAL_Delay()`
or use a busy-wait loop. Pattern phase is calculated from elapsed monotonic
milliseconds and must remain correct when the 32-bit millisecond counter wraps.
The output may change up to one main-loop iteration after a specified boundary.

Before initialization, the LED output defaults to off. An unknown or invalid
system state uses the `Fault` pattern; it must never silently leave the LED
unchanged.

### Acceptance Checks

- verify every pattern at its phase boundaries with a fake clock and fake LED;
- verify each pattern across a 32-bit millisecond-counter wrap;
- verify that changing state restarts the new pattern at its first on phase;
- verify that setting the same state does not restart the current pattern;
- verify `Boot → Idle`, `Running → Idle`, and an injected transition into
  `Fault`;
- verify on the NUCLEO-F446RE that the four states are visually distinguishable.

### Result

The current system state can be determined unambiguously from the LED pattern.

### Learning Topics

- finite-state machines;
- non-blocking time handling;
- GPIO;
- separating C++ interface from implementation.

## Stage 3 — Control One Motor without Feedback

### Tasks

- connect the motor driver and one motor;
- implement hardware driver enable and disable;
- implement direction control;
- implement PWM control;
- limit the maximum duty cycle;
- verify immediate stopping.

### Result

One motor starts safely, changes speed and direction, and then stops.

### Learning Topics

- STM32 timers;
- PWM;
- power drivers;
- the `MotorDriver` interface;
- safe output values during startup.

## Stage 4 — Control Two Motors

### Tasks

- connect the second motor;
- create independent left and right motor objects;
- implement `Forward`, `Backward`, `TurnLeft`, `TurnRight`, and `Stop`;
- remove blocking delays from motion scenarios;
- test with the wheels lifted before placing the platform on a surface.

### Result

The platform executes basic commands in an open-loop configuration.

### Learning Topics

- object composition;
- driver reuse;
- action coordination;
- limitations of control without feedback.

## Stage 5 — Encoders and Speed Measurement

### Tasks

- connect both motor encoders;
- configure hardware timers in encoder mode or use input interrupts;
- determine the direction sign;
- convert pulses into revolutions and linear speed;
- handle counter overflow;
- publish the values through diagnostics.

### Result

Direction, pulse count, and measured speed are available for each wheel.

### Learning Topics

- interrupts;
- timer encoder mode;
- atomic data access;
- time and units of measurement;
- measurement filtering.

## Stage 6 — Closed-Loop Wheel Speed Control

### Tasks

- implement an independent `WheelSpeedController` for each wheel;
- start with a PI controller;
- define the control period using a hardware timer;
- limit the control output;
- add integral anti-windup;
- tune the controller coefficients;
- verify straight-line motion.

### Result

Both wheels maintain their target speed under moderate load changes.

### Learning Topics

- feedback control;
- discrete PI/PID control;
- fixed-period calculations;
- numeric constraints in embedded systems;
- testing algorithms independently from hardware.

## Stage 7 — Sensors

### Tasks

- connect a distance sensor;
- connect a rain sensor;
- implement non-blocking acquisition;
- validate measurement ranges and errors;
- add filtering;
- publish measurements through diagnostics;
- stop motion when a nearby obstacle is detected.

### Result

The robot detects an obstacle in front of it, reports the rain state, and stops safely.

### Learning Topics

- I²C, GPIO, or ADC depending on the selected sensors;
- timeouts;
- data validation;
- filtering and peripheral fault diagnostics.

## Stage 8 — Safety and Robustness

### Tasks

- add `FaultManager`;
- configure an independent watchdog;
- monitor periodic control-loop execution;
- implement a single emergency-stop path;
- verify behavior after reset;
- disconnect sensors during operation;
- simulate an application-loop hang;
- document fault codes.

### Result

For every simulated critical failure, the motors transition to a safe state.

### Learning Topics

- watchdog operation;
- fail-safe behavior;
- hardware and software fault handling;
- reset-cause diagnostics;
- negative-scenario design.

## Stage 9 — v0.1 Demonstration

### Demonstration Scenario

1. The board starts and performs its self-test.
2. The status LED indicates `Idle`.
3. After receiving a command, the platform enters `Running`.
4. The robot travels a defined distance and performs a turn.
5. Both wheel speeds are controlled using encoder feedback.
6. The robot stops when an obstacle is detected.
7. Rain-sensor state is visible in telemetry.
8. An injected fault transitions the system into `Fault`.
9. In `Fault`, the motor driver is disabled in hardware.

## Definition of Done for v0.1

The version is complete when:

- the project builds reproducibly from a clean checkout;
- the firmware performs no dynamic memory allocation after startup;
- the runtime logic contains no blocking delays;
- the motors are disabled during boot and after any critical fault;
- both encoders provide stable readings;
- both wheels use closed-loop speed control;
- system states are represented through status LED patterns;
- a distance sensor and a rain sensor are integrated;
- the watchdog is verified by an injected hang;
- the main demonstration scenario runs repeatedly;
- the wiring diagram and build instructions are documented.

## Decisions Still Required

The following must be determined before purchasing power components:

1. The educational platform's approximate size and mass.
2. Wheel diameter and desired speed.
3. Motor voltage and stall current.
4. Required battery runtime.
5. Distance-sensor and rain-sensor models.
6. The format of the first wiring diagram.
