# Interrupt Controller

## What it is

An interrupt lets hardware request CPU attention. The CPU temporarily suspends ordinary execution, runs an interrupt service routine (ISR), and then resumes. The interrupt controller manages which requests are enabled, pending, and urgent enough to run.

On Cortex-M, this controller is the NVIC: Nested Vectored Interrupt Controller. A vector table associates exceptions with handler entry points. Exceptions include peripheral interrupts and core events such as faults.

## From event to handler

1. Hardware detects an event, such as a timer update or received byte.
2. The peripheral sets a status flag and, if enabled, requests an interrupt.
3. The NVIC considers enable state, masking, and priority.
4. The CPU saves context and enters the handler when eligible.
5. The handler services the source using its documented flag-clearing procedure.
6. The CPU returns to the interrupted execution.

Peripheral interrupt enable and NVIC enable are separate controls. Both need appropriate configuration. Clearing only an NVIC pending bit does not resolve a peripheral that continues asserting its request.

## Priority and latency

On Cortex-M, a lower numerical priority value means higher urgency. A sufficiently urgent interrupt can preempt another, subject to priority grouping and masks. Preemption priority determines nesting; subpriority can order pending requests without granting preemption.

Latency is the time from an event to handler execution. Long critical sections, higher-priority work, and memory activity can increase it. A priority setting is not a guarantee that a deadline will be met.

## What belongs in an ISR

Capture the minimum data, service the hardware source, and signal work for later processing. Avoid blocking waits, allocation, slow printing, and unbounded loops. Calling a delay that depends on an interrupt unable to preempt the current ISR can deadlock.

A timer ISR might increment a control-tick sequence number. The main loop consumes it, checks whether ticks were missed, and performs bounded control work. Shared counters still need a defined synchronization approach; see [RAM](ram.md).

GPIO edges may be routed through an external-interrupt block before reaching the NVIC. Mechanical buttons can produce several edges from one press, so receiving an interrupt does not eliminate the need for debouncing.

## YardBot example

Keep wheel-control scheduling more urgent than routine diagnostic traffic. If encoder hardware counts pulses autonomously, the CPU may read the counter periodically instead of handling every pulse. This reduces interrupt load, especially as wheel speed increases.

## Exercise

Configure a timer interrupt with motor power disconnected. Toggle a spare GPIO at handler entry and exit, and inspect pulse width and spacing with a logic analyzer. Then add controlled main-loop work and see whether timing changes. Avoid printing from the ISR during the measurement.

Expected result: you can distinguish interrupt frequency, handler duration, and scheduling delay.

## Check your understanding

- Why might an interrupt handler immediately run again after returning?
- Is numerical priority 2 more or less urgent than 5?
- Why can a blocking delay inside a handler hang the system?
- When can hardware encoder mode reduce interrupt load?

## Further reading

Consult the Cortex-M4 programming manual and RM0390 interrupt/EXTI material through the [documentation index](README.md#how-to-use-the-hardware-documentation). See [timers](timers.md) and [watchdogs](watchdogs-and-system-peripherals.md).
