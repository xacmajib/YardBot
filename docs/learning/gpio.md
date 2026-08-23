# GPIO — General-Purpose Input/Output

This module continues the register fundamentals and focuses on GPIO on the STM32F446RE. The goal is to understand not only which registers to modify, but what physically happens at a microcontroller pin.

## 1. What Is GPIO?

GPIO means **General-Purpose Input/Output**.

A GPIO pin is a microcontroller pin that software can configure for different purposes. At the simplest level, it can:

- produce a digital output signal;
- read a digital input signal.

For example:

```text
MCU output -> LED
button -> MCU input
MCU output -> motor-driver control input
sensor digital output -> MCU input
```

On STM32, pins are grouped into ports:

```text
GPIOA -> PA0 ... PA15
GPIOB -> PB0 ... PB15
GPIOC -> PC0 ... PC15
...
```

A name such as `PA5` therefore means:

```text
P  = pin/port naming convention
A  = GPIO port A
5  = pin number 5
```

The NUCLEO-F446RE onboard user LED `LD2` is connected to PA5.

---

## 2. A GPIO Pin Is More Than a Single Bit

A physical MCU pin contains several configurable hardware blocks.

A simplified model is:

```text
                         +---- input buffer ----> IDR
                         |
physical pin <-----------+
                         |
                  output driver
                         ^
                         |
                    output latch
                         ^
                         |
                    ODR / BSRR
```

Additional hardware selects:

- whether the pin is input, output, alternate function, or analog;
- push-pull or open-drain output type;
- pull-up or pull-down resistor;
- output switching speed;
- alternate peripheral function.

This is why configuring GPIO requires several registers rather than only `ODR`.

---

## 3. GPIO Modes — `MODER`

Each STM32 GPIO pin can operate in one of four main modes.

`MODER` uses two bits per pin:

| Bits | Mode |
|---|---|
| `00` | Input |
| `01` | General-purpose output |
| `10` | Alternate function |
| `11` | Analog |

For pin `n`, its field begins at bit `2 * n`.

For PA5:

```text
PA5 -> MODER bits 11:10
```

### Configure PA5 as output

```cpp
GPIOA->MODER &= ~(0b11U << (5U * 2U));
GPIOA->MODER |=  (0b01U << (5U * 2U));
```

The first operation clears the existing two-bit mode. The second selects output mode.

---

## 4. Input Mode

In input mode, the MCU does not actively drive the pin as a normal GPIO output. Instead, its input circuitry observes the electrical level on the pin.

```text
external signal
      |
      v
     pin -> input buffer -> IDR -> CPU
```

Software reads the state through `IDR`:

```cpp
const bool high = (GPIOC->IDR & (1U << 13)) != 0U;
```

Typical input sources include:

- buttons;
- switches;
- digital sensors;
- interrupt signals from external devices.

---

## 5. Output Mode

In output mode, software controls the output latch through `ODR` or `BSRR`.

```text
CPU -> ODR/BSRR -> output latch -> output driver -> pin
```

Set PA5 HIGH:

```cpp
GPIOA->BSRR = (1U << 5);
```

Set PA5 LOW:

```cpp
GPIOA->BSRR = (1U << (5U + 16U));
```

Output mode is commonly used for:

- LEDs;
- enable signals;
- chip-select lines;
- simple control signals;
- direction inputs of a motor driver.

GPIO should normally control a driver rather than power a motor or other high-current load directly.

---

## 6. Alternate Function Mode

A physical STM32 pin can often be connected internally to a peripheral instead of being controlled directly by GPIO software.

Examples include:

- UART TX/RX;
- SPI;
- I²C;
- timer PWM output;
- timer input capture.

This is **alternate function mode**.

Conceptually:

```text
                 +-> GPIO output logic
                 |
internal mux -----+-> USART
                 |
                 +-> SPI
                 |
                 +-> timer
                         |
                         v
                    physical pin
```

For example, if a timer generates PWM for a motor driver, software does not repeatedly set and reset the pin through `BSRR`. The timer peripheral controls the pin in hardware.

To use an alternate function we generally need to:

1. enable the corresponding peripheral clocks;
2. configure the pin as alternate function in `MODER`;
3. select the required alternate function in `AFRL` or `AFRH`;
4. configure the peripheral itself.

---

## 7. Analog Mode

Analog mode is used when the digital input/output circuitry should not control the pin in the normal GPIO way.

Typical use cases include:

- ADC input;
- DAC output;
- other analog peripheral functions.

For an ADC input, the voltage is not simply interpreted as digital `0` or `1`. The ADC measures it and converts it to a numeric value.

```text
analog voltage -> pin -> ADC -> numeric measurement
```

---

## 8. Digital HIGH and LOW

A GPIO pin deals with electrical voltage, while software deals with logical values.

Conceptually:

```text
LOW  -> logical 0
HIGH -> logical 1
```

On the STM32F446RE, GPIO logic uses the MCU's electrical specifications; it is not correct to assume that every voltage below exactly half of 3.3 V is LOW and every voltage above it is HIGH.

The datasheet defines guaranteed input-low and input-high voltage ranges.

The important rule is:

> Digital HIGH and LOW are voltage ranges defined by the hardware specification, not abstract C++ values existing independently of electronics.

Also, a 3.3 V STM32 GPIO must not automatically be assumed safe for arbitrary 5 V signals. Pin tolerance must be checked in the datasheet for the specific pin and operating mode.

---

## 9. Output Type — `OTYPER`

When a pin is an output, STM32 allows two important output-driver configurations:

- push-pull;
- open-drain.

`OTYPER` uses one bit per pin:

```text
0 = push-pull
1 = open-drain
```

### Configure PA5 as push-pull

```cpp
GPIOA->OTYPER &= ~(1U << 5);
```

### Configure PA5 as open-drain

```cpp
GPIOA->OTYPER |= (1U << 5);
```

---

## 10. Push-Pull Output

Push-pull is the normal choice for many digital outputs.

The output driver can actively drive the line both HIGH and LOW.

Simplified:

```text
HIGH:
VDD
 |
[driver ON]
 |
 +---- pin

LOW:
 +---- pin
 |
[driver ON]
 |
GND
```

Therefore the MCU actively drives:

```text
HIGH -> toward VDD
LOW  -> toward GND
```

Typical uses:

- LEDs;
- enable lines;
- direction-control signals;
- ordinary digital control outputs.

---

## 11. Open-Drain Output

Open-drain behaves differently.

The MCU can actively pull the line LOW, but it does not actively drive the line HIGH.

Simplified:

```text
VDD
 |
[pull-up resistor]
 |
 +--------- pin
 |
[MCU transistor]
 |
GND
```

When the transistor is ON:

```text
pin -> GND -> LOW
```

When the transistor is OFF:

```text
MCU releases the line
pull-up resistor -> HIGH
```

So an open-drain output effectively has these actions:

```text
0 -> actively pull LOW
1 -> release the line
```

This allows several devices to share a signal without one device actively driving HIGH while another drives LOW.

I²C is a classic example of a bus using open-drain behavior and pull-up resistors.

---

## 12. Why Open-Drain Needs a Pull-Up

If an open-drain output releases the line and nothing pulls it HIGH, the voltage is not guaranteed to have a valid logical state.

A pull-up resistor gives the released line a defined HIGH level:

```text
VDD
 |
 R
 |
 +---- signal
```

The resistor is important because it allows devices to pull the signal LOW without directly shorting an actively driven HIGH output to ground.

---

## 13. Floating Inputs

Suppose an input pin is connected to a button like this:

```text
pin ---- button ---- GND
```

When the button is pressed:

```text
pin = LOW
```

But what happens when the button is released?

Without another connection, the pin is **floating**.

A floating input does not have a reliably defined voltage. It can react to electrical noise and appear to switch unpredictably between HIGH and LOW.

Therefore unused or switch-controlled digital inputs normally need a defined default state.

This is the purpose of pull-up and pull-down resistors.

---

## 14. Pull-Up and Pull-Down — `PUPDR`

STM32 contains configurable internal weak pull resistors.

`PUPDR` uses two bits per pin:

| Bits | Configuration |
|---|---|
| `00` | No pull-up / pull-down |
| `01` | Pull-up |
| `10` | Pull-down |
| `11` | Reserved |

### Pull-up

```text
VDD
 |
[weak resistor]
 |
 +---- pin ---- button ---- GND
```

Button released:

```text
pin = HIGH
```

Button pressed:

```text
pin = LOW
```

Notice that this makes the button **active-low**.

### Pull-down

```text
VDD ---- button ---- pin
                     |
                [weak resistor]
                     |
                    GND
```

Button released:

```text
pin = LOW
```

Button pressed:

```text
pin = HIGH
```

---

## 15. Configure an Input with Pull-Up

Suppose PC13 should be an input with an internal pull-up.

First select input mode:

```cpp
GPIOC->MODER &= ~(0b11U << (13U * 2U));
```

Then clear the pull configuration and select pull-up:

```cpp
GPIOC->PUPDR &= ~(0b11U << (13U * 2U));
GPIOC->PUPDR |=  (0b01U << (13U * 2U));
```

Read it:

```cpp
const bool high = (GPIOC->IDR & (1U << 13)) != 0U;
```

If a button connects the pin to ground, then:

```cpp
const bool pressed = (GPIOC->IDR & (1U << 13)) == 0U;
```

because the button is active-low.

---

## 16. Output Speed — `OSPEEDR`

STM32 GPIO outputs have configurable output speed.

This setting controls the electrical switching characteristics of the output driver, especially how quickly the signal edges change.

It does **not** mean:

```text
LOW speed  = CPU changes pin rarely
HIGH speed = CPU changes pin frequently
```

The CPU can still write the GPIO register whenever software executes the write.

Instead, `OSPEEDR` affects how aggressively the physical output transitions electrically.

Why not always select the highest speed?

Faster edges can cause:

- more electromagnetic interference;
- more ringing and signal-integrity problems;
- higher transient current;
- unnecessary electrical noise.

A good embedded principle is:

> Use only as much GPIO output speed as the signal actually requires.

For a slowly blinking LED, there is no reason to use the fastest output setting.

---

## 17. `AFRL` and `AFRH`

Alternate functions are selected through two registers:

```text
AFRL -> pins 0...7
AFRH -> pins 8...15
```

Each pin gets a four-bit alternate-function field.

Conceptually:

```text
PA2 -> AF number -> USART / timer / other peripheral
```

The exact mapping is not arbitrary. The STM32 datasheet contains an alternate-function table showing which peripherals can be connected to each physical pin.

This is important when planning YardBot pin assignments: not every timer/UART/SPI signal can be routed to every GPIO pin.

---

## 18. Complete PA5 LED Configuration

For the NUCLEO-F446RE onboard LED:

```cpp
#include "stm32f446xx.h"

int main()
{
    // 1. Enable GPIOA peripheral clock.
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    // 2. PA5 = general-purpose output.
    GPIOA->MODER &= ~(0b11U << (5U * 2U));
    GPIOA->MODER |=  (0b01U << (5U * 2U));

    // 3. Push-pull output.
    GPIOA->OTYPER &= ~(1U << 5);

    // 4. No pull-up / pull-down.
    GPIOA->PUPDR &= ~(0b11U << (5U * 2U));

    // 5. Turn LED on atomically.
    GPIOA->BSRR = (1U << 5);

    while (true)
    {
    }
}
```

This example shows an important initialization pattern:

```text
clock
  -> mode
  -> electrical configuration
  -> initial output state
  -> use pin
```

In production embedded code, the exact ordering may also be chosen carefully to prevent unwanted output glitches during initialization.

---

## 19. GPIO and Current Limits

A GPIO pin is a logic interface, not a general-purpose power supply.

Even when a pin can directly drive a small LED through an appropriate resistor, it cannot safely power arbitrary loads.

Never connect a motor directly to GPIO:

```text
WRONG:
STM32 GPIO -> motor
```

Instead:

```text
STM32 GPIO/PWM
       |
       v
 motor driver
       |
       v
     motor
```

The motor driver handles the high current and motor voltage. The MCU supplies only control signals.

The exact current limits for GPIO pins and ports must be taken from the STM32F446 datasheet rather than guessed.

---

## 20. GPIO Configuration Is Hardware Configuration

Code such as:

```cpp
GPIOA->MODER |= ...;
```

may look like ordinary C++, but its purpose is to reconfigure actual transistor-level hardware connected to the MCU pin.

A useful mental model is:

```text
C++ expression
     |
     v
CPU store instruction
     |
     v
memory-mapped register
     |
     v
GPIO hardware configuration
     |
     v
physical voltage/current behavior at pin
```

Understanding this chain is much more important than memorizing register names.

---

# Key Questions and Answers

## Q1. What is the difference between a GPIO port and a GPIO pin?

A GPIO port is a peripheral containing a group of pins.

For example:

```text
GPIOA = entire port
PA5   = pin 5 of GPIOA
```

Registers such as `MODER`, `IDR`, and `ODR` belong to the entire port and contain bits or fields for individual pins.

---

## Q2. If PA5 is an output, does writing `1` mean that exactly 3.3 V will always appear on it?

Do not treat it as an ideal voltage source. A logical HIGH means the output driver produces a voltage satisfying the electrical HIGH specification under allowed load conditions.

Actual voltage depends on supply voltage, current load, and the electrical characteristics specified in the datasheet.

---

## Q3. Why does a GPIO input need pull-up or pull-down?

It does not always need one. If an external device always actively drives the signal HIGH or LOW, an internal pull may be unnecessary.

But an input that can otherwise become electrically disconnected needs a defined default state. Without it, the pin can float and produce unpredictable readings.

---

## Q4. Why does a button with pull-up read `0` when pressed?

Because the pull-up creates the default HIGH state, while pressing the button connects the pin to ground.

```text
released -> HIGH -> 1
pressed  -> LOW  -> 0
```

This is called an active-low signal.

---

## Q5. What is the main difference between push-pull and open-drain?

Push-pull actively drives both HIGH and LOW.

Open-drain actively drives LOW but releases the line for HIGH. A pull-up resistor then creates the HIGH level.

---

## Q6. Why is I²C commonly open-drain?

Because multiple devices share the same bus lines. Devices can safely pull a shared line LOW, while no device actively forces it HIGH against another device.

When everybody releases the line, the pull-up resistor makes it HIGH.

---

## Q7. Does `OSPEEDR` control how frequently I can call `GPIOA->BSRR`?

No.

`OSPEEDR` configures the physical output driver's switching characteristics. It does not control the execution frequency of CPU register writes.

---

## Q8. Why use alternate function instead of manually toggling GPIO for UART or PWM?

Because dedicated peripherals implement the protocol or timing in hardware.

For PWM, for example, a timer can generate precise periodic transitions without the CPU manually changing the GPIO state on every edge.

This is more accurate and leaves the CPU free for other work.

---

## Q9. Can every STM32 pin perform every alternate function?

No.

Each pin supports a defined set of alternate functions. The mapping must be checked in the MCU datasheet.

This matters when choosing pins for timers, PWM, UART, SPI, I²C, and other YardBot peripherals.

---

## Q10. Can GPIO directly control a DC motor?

No, not safely as a power source.

The GPIO controls a motor driver. The driver switches the motor's much larger current and possibly a different supply voltage.

---

## Q11. Why configure an output before using `ODR` or `BSRR`?

`ODR`/`BSRR` control the GPIO output latch, but whether that latch drives the physical pin depends on the pin mode and peripheral configuration.

The register can therefore contain an output value even when the pin is not currently operating as a general-purpose output.

---

## Q12. Is `IDR` useful when a pin is configured as output?

The input path and its exact availability depend on the GPIO mode and device behavior. Conceptually, `IDR` represents what the input circuitry sees, whereas `ODR` represents the output latch.

Do not use `IDR` as a substitute for understanding the configured mode and the datasheet-defined behavior.

---

# Practical Rules to Remember

1. GPIO pins are physical electrical interfaces controlled through memory-mapped registers.
2. `MODER` chooses input, output, alternate-function, or analog mode.
3. `ODR`/`BSRR` control the GPIO output latch.
4. `IDR` reads the GPIO input path.
5. Push-pull actively drives both HIGH and LOW.
6. Open-drain actively pulls LOW and releases the line for HIGH.
7. Floating inputs should be avoided.
8. Pull-up/pull-down resistors provide a default input state when required.
9. `OSPEEDR` controls electrical edge characteristics, not CPU execution speed.
10. Alternate-function mappings must be checked before assigning pins.
11. GPIO has strict electrical limits; it is not a power output.
12. Motors and other high-current loads require external drivers.

# Mini Self-Check

Before moving on, you should be able to explain:

- what `PA5` means;
- why one physical pin has several configuration registers;
- the four GPIO modes;
- what happens physically in input mode;
- what happens physically in output mode;
- the difference between push-pull and open-drain;
- why open-drain normally requires a pull-up;
- what a floating input is;
- the difference between pull-up and pull-down;
- why a pull-up button is usually active-low;
- what `OSPEEDR` really controls;
- why PWM should normally be generated by a timer rather than manually toggling GPIO;
- why a GPIO cannot directly power a motor;
- why alternate-function pin mapping matters when designing YardBot.
