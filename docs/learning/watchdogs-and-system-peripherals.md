# Watchdogs and Other System Peripherals

## What a watchdog does

A watchdog is a hardware deadline for software to demonstrate progress. If software fails to refresh it in time, it triggers a reset. It can recover from certain hangs, but does not prove the application is making correct decisions.

The STM32F446 provides independent and window watchdogs. Consult their individual clock and timeout rules in RM0390 through the [documentation index](README.md#how-to-use-the-hardware-documentation).

## Independent and window watchdogs

An independent watchdog uses a separate low-speed clock, reducing dependence on the main application clock. Its timing includes oscillator tolerance, so calculate bounds rather than assuming an exact nominal timeout.

A window watchdog requires refresh during a permitted interval. Refreshing too late indicates missing progress; refreshing too early can also indicate a software fault. Its clock dependency differs from the independent watchdog's, so the two are not interchangeable.

## Refresh only after useful progress

Refreshing from an unconditional timer ISR can hide a hung main loop: interrupts continue running and the watchdog remains satisfied.

For YardBot, a supervisor should check that required activities advanced during the monitoring interval, including control processing and the system-state loop. Sensor health should be judged according to its expected update rate and the fault policy, not by requiring every sensor to produce a sample on every tick.

```text
check progress and deadlines
    -> healthy: refresh watchdog
    -> unhealthy: request safe stop; withhold refresh as appropriate
```

Choose a timeout longer than legitimate worst-case execution, with tolerance margin, but compatible with the required recovery time. A watchdog is a fallback; known critical faults should disable the motor driver immediately.

## Reset must lead to safe outputs

During reset, firmware is not actively enforcing outputs. The motor driver's enable input therefore needs a verified inactive hardware default, such as a suitable pull resistor. Startup must enter `Boot`, initialize safely, and reach `Idle` rather than automatically resume the last motion command.

Capture reset-cause flags early, before clearing them. Report whether restart followed power-on, watchdog, or another reset source where the hardware supports that distinction.

## Other system peripherals

| Peripheral or function | Purpose | Possible YardBot use |
|---|---|---|
| Power/reset supervision | Detect supply conditions and hold/reset logic appropriately | Predictable behavior during supply drops |
| RTC and backup domain | Keep time or selected state when supported power remains | Event timestamps in a later version |
| CRC unit | Accelerate an error-detection calculation | Check stored records; CRC is not authentication |
| DMA | Move data between peripherals and memory | Buffered acquisition and diagnostics |
| Debug hardware | Breakpoints, inspection, and tracing | Diagnose startup and timing faults |

Backup retention depends on the power arrangement and configuration; it is not equivalent to Flash. A voltage detector or brownout reset also does not replace motor power protection.

## Exercise

With motor power disconnected, enable the watchdog and deliberately stop refreshing it. Confirm a restart and record the reset cause. Next, simulate a main-loop hang while interrupts remain active and confirm that the health-check design still permits a watchdog reset.

Expected result: after both injected failures, startup reaches a safe state and diagnostic evidence identifies the restart. Check debugger freeze settings; behavior while halted can differ from standalone operation. Final motor-disable verification belongs to the roadmap's controlled hardware tests.

## Check your understanding

- Why can refreshing a watchdog in an ISR hide a hang?
- Why is a software-written motor-disable value insufficient during reset?
- What determines a useful timeout margin?
- Why is a CRC not proof that a message is authentic?

## Further reading

See [clock control](clock-control-hardware.md), [interrupts](interrupt-controller.md), and [Stage 8 of the roadmap](../roadmap.md#stage-8--safety-and-robustness). Use the IWDG, WWDG, RCC, and power-control chapters linked from the [documentation index](README.md#how-to-use-the-hardware-documentation).
