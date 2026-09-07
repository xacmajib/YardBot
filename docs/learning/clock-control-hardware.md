# Clock-Control Hardware

## What it is

A clock is a repeating signal that advances digital hardware. The CPU, buses, timers, and serial interfaces derive their timing from selected clock sources and dividers. Clock-control hardware selects and distributes those signals.

STM32 calls its central block RCC: Reset and Clock Control. It also enables peripheral clocks and controls peripheral resets.

## Sources and the clock tree

| Term | Meaning |
|---|---|
| Internal oscillator | On-chip timing source; accuracy varies with operating conditions |
| External clock/crystal | Board-provided source with its own electrical requirements |
| PLL | Phase-locked loop that derives clock frequencies from a source |
| Prescaler | Divider that slows a clock for a destination |
| Clock gate | Enables or stops clock delivery to a hardware block |

STM32 commonly names high-speed sources HSI/HSE and low-speed sources LSI/LSE, where I/E means internal/external. The actual board may supply an external clock rather than a fitted crystal; inspect its schematic and configuration.

```text
source -> optional PLL -> system clock -> AHB divider -> CPU/bus domain
                                                    -> APB dividers -> peripherals
```

This is a simplified view. Some peripherals have additional clock selectors and special paths.

## Why clock configuration affects behavior

UART baud timing, timer frequency, and ADC conversion timing depend on their input clocks. Changing the system clock without updating dependent settings can make serial text unreadable or control periods incorrect.

Do not assume a timer uses the APB clock directly. STM32F446 timer clocks depend on APB prescalers and the TIMPRE setting. Inspect the selected clock-tree configuration before applying a timer formula.

Enabling a GPIO clock also does not configure its pin mode. Clock gating, peripheral register setup, pin alternate-function setup, and interrupt setup are distinct steps.

## Initialization sequence

Use the device-supported sequence to establish voltage scaling and Flash latency, start the required oscillator/PLL, wait for readiness with a bounded timeout, and switch sources. Respect bus and peripheral frequency limits throughout the transition, not just in the final configuration.

Flash accesses can require wait states at higher frequencies. Raising CPU speed without suitable memory and power settings can make execution unreliable. Generated configuration is a useful starting point, but its assumed input clock must match the board.

## YardBot example

Before configuring motor PWM, record the source, system clock, APB clocks, and actual timer clocks. After a clock change, recheck PWM frequency, the 100 Hz control period, diagnostic baud rate, and sensor timing. Keep motor enable inactive until initialization succeeds.

## Exercise

Inspect the generated clock configuration and prepare a table of source frequency, PLL/divider settings, CPU clock, APB clocks, and one timer's input clock. Calculate a timer period and compare it with a measured GPIO waveform.

Expected result: the timing calculation starts with a verified peripheral clock rather than the MCU's advertised maximum speed.

## Check your understanding

- Why might a timer clock differ from its APB bus clock?
- Why must software wait for oscillator readiness?
- Why can changing clocks break UART communication?
- How does enabling a clock differ from configuring a peripheral?

## Further reading

Find the RCC clock tree and Flash latency requirements through the [documentation index](README.md#how-to-use-the-hardware-documentation). See [buses](buses.md), [timers](timers.md), and [Flash](flash-memory.md).
