# Debugging the YardBot C++ Firmware

Use the NUCLEO-F446RE's onboard ST-LINK and a Debug build to verify that the
debugger can stop inside application C++ code, inspect state, and resume.

## Preparation

1. Connect the ST-LINK USB port using a data-capable cable.
2. Build the `Debug` preset as described in [Flashing Firmware](flashing.md).
3. Open `project/YardBotSTM32` in your configured STM32 development environment
   with its ST-LINK debug support. Select the STM32F446RE target and the Debug
   ELF: `build/Debug/YardBotSTM32.elf` relative to that project directory.
4. Use the IDE's ST-LINK/SWD debug launch configuration to load the ELF and
   start a debug session. Exact menu labels depend on the development environment.
   The source and flashed firmware must match.

## Breakpoint check

1. Set a breakpoint in `Platform/Robot.cpp` on the executable statement
   `_bootStartedAtMs = _clock.milliseconds();` inside `Robot::initialize()`.
2. Start debugging, or restart the target in the debugger, then resume if it
   initially stops at `main()`. The initialization breakpoint should be hit.
3. Step over the timestamp assignment and inspect `_bootStartedAtMs` through
   `this` in the variables/watch view. Inspect a CPU register such as `PC`
   in the registers view to verify register access.
4. Step over the `setState(SystemState::Boot, ...)` call and inspect the system
   controller's `_currentState`; it should be `Boot`.
5. Disable the breakpoint and resume execution. The application should reach
   `Idle` and continue its heartbeat. A paused debugger stops normal main-loop
   progress, so assess LED timing while execution is running.

For startup logs, open the [COM-port monitor](serial-console.md) before restarting
the target. Debug stepping can affect the timing observed during startup.

## Bootstrap completion record

Story [#2](https://github.com/xacmajib/YardBot/issues/2) establishes the firmware
foundation. During development on **2026-10-02**, the developer confirmed the
debugging check and a successful build without warnings; the board's Boot/Idle
LED behavior and UART startup messages were also demonstrated. The issue's
clean-checkout build criterion had already been marked complete.

Running/Fault hardware checks, permitted-transition enforcement, and motor
permission are tracked in Story [#3](https://github.com/xacmajib/YardBot/issues/3).
