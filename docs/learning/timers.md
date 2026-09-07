# Timers

## What they are

A hardware timer counts clock ticks or external events. It can produce periodic events, generate output waveforms, timestamp input edges, or count encoder transitions while the CPU does other work.

A software delay waits for time to pass. A hardware timer can make something happen at a configured time without keeping the CPU in a waiting loop.

## Counter, prescaler, and period

For a simple edge-aligned upcounter driven by its internal timer clock:

```text
counter_frequency = timer_clock / (PSC + 1)
update_frequency  = timer_clock / ((PSC + 1) * (ARR + 1))
```

`PSC` is the prescaler register and `ARR` is the auto-reload register. The counter visits 0 through ARR, inclusive. Other counting modes, repetition counters, and update sources can change event timing.

For an assumed 90 MHz timer clock, PSC = 89 gives a 1 MHz counter. ARR = 9999 then gives 100 updates per second, matching YardBot's initial 100 Hz control period. These are illustrative settings: derive the real timer clock from the configured clock tree first.

## Useful operating modes

| Mode | Hardware action | YardBot use |
|---|---|---|
| Periodic update | Raise an event at the end of a count period | Schedule wheel control |
| PWM | Compare count against a threshold to switch an output | Motor-driver speed input |
| Input capture | Save the count when an input edge occurs | Measure pulse timing |
| Encoder | Count quadrature input transitions | Measure wheel movement |

For active-high PWM mode 1 with edge-aligned upcounting, duty is approximately `CCR / (ARR + 1)` when the output is active while CNT < CCR. Confirm polarity and endpoint handling before using this relationship. A timer pin controls a motor driver; it does not supply motor power.

Channels of one timer generally share a counter and period. Two PWM channels can have different duty cycles but cannot necessarily have unrelated frequencies. Timer allocation is therefore part of the pin and resource plan.

## Timing in YardBot

Use a timer event to record that control work is due, then run the bounded calculation promptly. A boolean flag can silently merge several missed ticks; a sequence counter or timestamp lets the application detect lateness. Treat missed deadlines according to the fault policy.

Encoder counters wrap. Compute differences using an approach matched to the counter width and sample often enough to remove ambiguity. Signed movement inferred from modular differences requires less than half the counter range of movement between samples. Encoder counts per wheel revolution must include decoding mode and gearbox ratio.

## Exercise

Configure a timer for a known periodic event and toggle a spare GPIO in its handler. Measure the output with a logic analyzer if available. One toggle per event produces a full square-wave cycle every two events: a 100 Hz event gives a 50 Hz square wave.

Expected result: measured timing agrees with the clock and divider calculation, and the main loop remains responsive.

## Check your understanding

- Why do the formulas contain `+ 1`?
- How do PWM frequency and duty cycle differ?
- Why can a single pending flag hide a missed control deadline?

## Further reading

Read [clock control](clock-control-hardware.md) and [interrupts](interrupt-controller.md). Use RM0390's chapter for the specific timer instance through the [documentation index](README.md#how-to-use-the-hardware-documentation).
