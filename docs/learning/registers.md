# MCU Registers

This module introduces peripheral registers using the STM32F446RE as the main example. The goal is not to memorize addresses, but to understand how software controls MCU hardware through memory-mapped registers.

## 1. What Is a Register?

A **register** is a small hardware storage location used to configure a peripheral, control it, or read its current state.

Examples:

- configure a GPIO pin as input or output;
- set an output pin HIGH or LOW;
- read the current voltage level on an input pin;
- enable a peripheral clock;
- configure a timer;
- check whether a UART byte has arrived.

Peripheral registers are usually 8, 16, or 32 bits wide. On the STM32F446RE, most peripheral registers are 32-bit registers.

A register is not an ordinary RAM variable. It is physically connected to hardware logic inside the MCU.

```text
CPU
 |
 | memory bus
 v
register address ----> peripheral register ----> hardware
                                      |
                                      +----> GPIO / timer / UART / ADC / ...
```

Writing a value to such an address changes hardware state. Reading from it obtains information from hardware.

---

## 2. Memory-Mapped I/O

STM32 peripherals use **memory-mapped I/O**.

This means peripheral registers have addresses in the MCU address space, so the CPU accesses them using ordinary load/store instructions.

For example, on STM32F446RE:

```text
GPIOA base address = 0x40020000
```

Some GPIOA registers are located at fixed offsets from that base address:

| Register | Offset | Address |
|---|---:|---:|
| `MODER` | `0x00` | `0x40020000` |
| `IDR` | `0x10` | `0x40020010` |
| `ODR` | `0x14` | `0x40020014` |
| `BSRR` | `0x18` | `0x40020018` |

Conceptually:

```cpp
volatile uint32_t* odr =
    reinterpret_cast<volatile uint32_t*>(0x40020014U);
```

Then:

```cpp
*odr |= (1U << 5);
```

changes bit 5 of `GPIOA_ODR`.

In real STM32 code we normally do not hard-code addresses. CMSIS provides typed structures and definitions such as:

```cpp
GPIOA->ODR
GPIOA->IDR
GPIOA->BSRR
RCC->AHB1ENR
```

These names ultimately refer to the same memory-mapped hardware addresses.

---

## 3. Register Bits

A 32-bit register contains 32 individual bits:

```text
31                              0
+--------------------------------+
| 0 0 0 0 ... 0 0 0 0 0 0 0 0 |
+--------------------------------+
```

Each bit, or group of bits, has a meaning defined by the MCU reference manual.

For example, one bit can mean:

```text
0 = disabled
1 = enabled
```

while a two-bit field can encode four states:

```text
00 = input
01 = output
10 = alternate function
11 = analog
```

The meaning is hardware-specific. We must always check the reference manual or the STM32 device headers.

---

## 4. Bit Masks

To manipulate only selected bits, we use bit masks.

### Set a bit

```cpp
register_value |= (1U << bit);
```

Example: set bit 5:

```cpp
GPIOA->ODR |= (1U << 5);
```

### Clear a bit

```cpp
register_value &= ~(1U << bit);
```

Example:

```cpp
GPIOA->ODR &= ~(1U << 5);
```

### Toggle a bit

```cpp
register_value ^= (1U << bit);
```

Example:

```cpp
GPIOA->ODR ^= (1U << 5);
```

### Test a bit

```cpp
if ((GPIOA->IDR & (1U << 5)) != 0U)
{
    // bit is set
}
```

---

## 5. What Does `1U << 5` Mean?

`1U` means the integer value `1` with an **unsigned** type.

```cpp
1U << 5
```

shifts the binary value `1` five positions to the left:

```text
00000001
       |
       +-- bit 0

1U << 5

00100000
  |
  +-- bit 5
```

The result is a mask where only bit 5 is set.

The `U` suffix is commonly used in embedded code because register operations are normally performed on unsigned values. It also avoids unnecessary signed-integer behavior during bit operations.

Binary literals may also use the suffix:

```cpp
0b11U
```

This means the unsigned binary value `11`, which is decimal `3`.

---

## 6. Multi-Bit Fields

Some register settings use more than one bit.

For GPIO mode, every pin uses two bits in `MODER`.

For pin `n`, the field begins at:

```text
2 * n
```

For `PA5`:

```text
2 * 5 = 10
```

Therefore PA5 uses bits 11:10 in `GPIOA->MODER`.

GPIO mode encoding:

```text
00 = Input
01 = General-purpose output
10 = Alternate function
11 = Analog
```

To configure PA5 as an output, first clear both bits:

```cpp
GPIOA->MODER &= ~(0b11U << (5U * 2U));
```

Then write `01`:

```cpp
GPIOA->MODER |=  (0b01U << (5U * 2U));
```

Why clear first?

Because the old field could contain any value. For example, if it contained `10` and we only OR with `01`, the result would become `11`, not `01`.

A common safe pattern for a multi-bit field is therefore:

```cpp
reg &= ~field_mask;
reg |= new_value;
```

---

## 7. Peripheral Clock Registers

Before using most STM32 peripherals, their clock must be enabled.

GPIOA is connected to the AHB1 bus. Its clock is controlled by `RCC->AHB1ENR`.

For GPIOA, bit 0 is `GPIOAEN`.

```cpp
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
```

Conceptually this is equivalent to:

```cpp
RCC->AHB1ENR |= (1U << 0);
```

Without the peripheral clock, accesses to the peripheral cannot be relied upon to operate as intended.

This gives an important embedded pattern:

```text
Enable peripheral clock
        |
        v
Configure peripheral registers
        |
        v
Use peripheral
```

---

## 8. GPIO Register Overview

For each GPIO port (`GPIOA`, `GPIOB`, `GPIOC`, ...), STM32 provides a set of registers.

Important registers include:

| Register | Purpose |
|---|---|
| `MODER` | Select pin mode |
| `OTYPER` | Select push-pull or open-drain output |
| `OSPEEDR` | Select output switching speed |
| `PUPDR` | Configure pull-up / pull-down resistors |
| `IDR` | Read pin input state |
| `ODR` | Read/write output latch state |
| `BSRR` | Atomically set/reset output bits |
| `AFRL` / `AFRH` | Select alternate peripheral function |

The important idea is that **GPIOA is a peripheral block**, while `MODER`, `IDR`, `ODR`, and `BSRR` are individual registers inside that block.

```text
GPIOA
 |
 +-- MODER
 +-- OTYPER
 +-- OSPEEDR
 +-- PUPDR
 +-- IDR
 +-- ODR
 +-- BSRR
 +-- AFRL
 +-- AFRH
```

---

## 9. Relationship Between GPIOA and PA5

`GPIOA` represents the entire GPIO port A.

The port contains pins:

```text
PA0
PA1
PA2
...
PA15
```

Registers such as `ODR` contain fields for all these pins.

For `ODR`, each pin corresponds to one bit:

```text
ODR bit 0  -> PA0
ODR bit 1  -> PA1
ODR bit 2  -> PA2
...
ODR bit 5  -> PA5
...
ODR bit 15 -> PA15
```

Therefore:

```cpp
GPIOA->ODR |= (1U << 5);
```

means:

> Set the output latch for PA5.

The register itself is not "linked only to PA5". It belongs to the entire GPIOA peripheral, and individual bits correspond to individual pins.

---

## 10. `ODR` — Output Data Register

`ODR` stores the output state requested for GPIO pins.

Example:

```cpp
GPIOA->ODR |= (1U << 5);
```

sets PA5 HIGH.

```cpp
GPIOA->ODR &= ~(1U << 5);
```

sets PA5 LOW.

You can also read `ODR`:

```cpp
const bool output_high = (GPIOA->ODR & (1U << 5)) != 0U;
```

### Important limitation: read-modify-write

This expression:

```cpp
GPIOA->ODR |= (1U << 5);
```

usually becomes a sequence conceptually similar to:

```text
read ODR
modify value in CPU
write complete ODR back
```

That sequence is not inherently atomic.

If an interrupt or another execution context modifies `ODR` between the read and the write, one update can overwrite another.

This is one of the main reasons STM32 provides `BSRR`.

---

## 11. `BSRR` — Bit Set/Reset Register

`BSRR` lets software set or reset GPIO output bits with a **single register write**.

It is 32 bits wide:

```text
31               16 15                0
+------------------+------------------+
| reset bits       | set bits         |
+------------------+------------------+
```

For pin `n`:

- bit `n` sets the pin;
- bit `n + 16` resets the pin.

### Set PA5

```cpp
GPIOA->BSRR = (1U << 5);
```

### Reset PA5

```cpp
GPIOA->BSRR = (1U << (5U + 16U));
```

or:

```cpp
GPIOA->BSRR = (1U << 21);
```

### Why is this better than changing `ODR`?

Because no read-modify-write sequence is required.

```cpp
GPIOA->BSRR = (1U << 5);
```

is a single write operation from the software point of view.

This makes independent bit updates safe against the common `ODR` read-modify-write race.

### Does `BSRR` change `ODR`?

Yes.

`BSRR` is another hardware interface to the same GPIO output latch.

After:

```cpp
GPIOA->BSRR = (1U << 5);
```

bit 5 in `ODR` becomes `1`.

After:

```cpp
GPIOA->BSRR = (1U << 21);
```

bit 5 in `ODR` becomes `0`.

So `BSRR` is not a separate second output state. It changes the GPIO output state represented by the output latch.

---

## 12. `IDR` — Input Data Register

`IDR` reports the current logical level detected on the GPIO input path.

Example:

```cpp
const bool high = (GPIOC->IDR & (1U << 13)) != 0U;
```

This can be used, for example, to inspect the state of a button connected to PC13.

Unlike `ODR`, `IDR` is used for reading hardware state.

There is no `BSRR` equivalent for `IDR` because software does not set or reset an input signal. The external electrical state of the pin determines what the input logic reads.

A useful distinction is:

```text
ODR / BSRR -> software controls output latch
IDR        -> software observes input state
```

---

## 13. `ODR` vs `IDR`

These registers answer different questions.

`ODR` answers:

> What output value did software request?

`IDR` answers:

> What logical value does the input circuitry currently see?

These values are often equal when the pin is configured as a normal output, but they are conceptually different pieces of hardware state.

For debugging, this distinction is important.

---

## 14. Example: Configure and Control the NUCLEO-F446RE LED

The NUCLEO-F446RE user LED `LD2` is connected to `PA5`.

### Step 1 — Enable GPIOA clock

```cpp
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
```

### Step 2 — Configure PA5 as output

```cpp
GPIOA->MODER &= ~(0b11U << (5U * 2U));
GPIOA->MODER |=  (0b01U << (5U * 2U));
```

### Step 3 — Turn LED on

```cpp
GPIOA->BSRR = (1U << 5);
```

### Step 4 — Turn LED off

```cpp
GPIOA->BSRR = (1U << 21);
```

Complete minimal example:

```cpp
#include "stm32f446xx.h"

int main()
{
    RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;

    GPIOA->MODER &= ~(0b11U << (5U * 2U));
    GPIOA->MODER |=  (0b01U << (5U * 2U));

    GPIOA->BSRR = (1U << 5);

    while (true)
    {
    }
}
```

This is deliberately low-level code. Later we can wrap the same operations behind a C++ GPIO abstraction.

---

## 15. Example: Toggle PA5 Using `ODR`

For learning purposes:

```cpp
GPIOA->ODR ^= (1U << 5);
```

This toggles PA5.

However, note that `^=` is a read-modify-write operation. If multiple execution contexts may modify the same register, this can introduce a race.

For simple early experiments where only one execution path touches the port, it is useful and easy to understand.

---

## 16. Example: Read a GPIO Input

Suppose PC13 is configured as an input.

```cpp
const bool pin_high = (GPIOC->IDR & (1U << 13)) != 0U;
```

Expanded conceptually:

```cpp
const uint32_t all_port_c_inputs = GPIOC->IDR;
const uint32_t pc13_mask = (1U << 13);
const bool pin_high = (all_port_c_inputs & pc13_mask) != 0U;
```

The mask removes all bits except the one we care about.

---

## 17. `volatile` and Hardware Registers

Hardware registers can change independently of normal program flow.

For example:

- an external pin changes voltage;
- a timer counter increments;
- UART hardware receives a byte;
- an interrupt flag is set by hardware.

Therefore register definitions are normally `volatile`.

Conceptually:

```cpp
volatile uint32_t register_value;
```

`volatile` tells the compiler that every requested access is significant and must not be optimized away as if the value were an ordinary variable.

For example, the compiler must not assume that two consecutive reads from a hardware register return the same value.

### What `volatile` does NOT provide

`volatile` does **not** automatically provide:

- thread safety;
- atomicity;
- mutual exclusion;
- synchronization between cores;
- protection against interrupts.

It primarily controls compiler optimization of accesses to that object.

---

## 18. Register Access Through CMSIS Structures

CMSIS defines peripheral structures similar in concept to:

```cpp
struct GPIO_TypeDef
{
    volatile uint32_t MODER;
    volatile uint32_t OTYPER;
    volatile uint32_t OSPEEDR;
    volatile uint32_t PUPDR;
    volatile uint32_t IDR;
    volatile uint32_t ODR;
    volatile uint32_t BSRR;
    // ...
};
```

`GPIOA` is effectively a pointer to such a structure located at the GPIOA base address.

Conceptually:

```cpp
GPIO_TypeDef* GPIOA =
    reinterpret_cast<GPIO_TypeDef*>(0x40020000U);
```

Therefore:

```cpp
GPIOA->ODR
```

means:

> Access the `ODR` field at its defined offset from the GPIOA peripheral base address.

This is why `GPIOA->ODR` looks like normal C/C++ structure access even though it controls physical hardware.

---

## 19. Read-Only, Write-Only, and Read/Write Registers

Not every hardware register supports the same access type.

A reference manual can define a register as:

- read-only;
- write-only;
- read/write.

Examples conceptually:

```text
IDR  -> read input state
ODR  -> read/write output latch
BSRR -> write commands to set/reset output bits
```

Never assume that reading or writing a register is valid just because C++ syntax allows it. The hardware specification determines legal access.

---

## 20. Why We Should Avoid Magic Numbers

This works:

```cpp
GPIOA->ODR |= 0x20U;
```

because:

```text
0x20 = 0010 0000b = 1U << 5
```

But this is clearer:

```cpp
GPIOA->ODR |= (1U << 5);
```

And STM32-provided symbolic definitions are often even better:

```cpp
RCC->AHB1ENR |= RCC_AHB1ENR_GPIOAEN;
```

Good register code should make the hardware meaning visible rather than force the reader to decode arbitrary constants.

---

# Key Questions and Answers

## Q1. What is the connection between a register and `PA5`?

`PA5` is one physical pin inside GPIO port A. GPIOA registers describe or control the whole port. Individual bits or bit fields inside those registers correspond to PA0...PA15.

For example, `ODR` bit 5 corresponds to PA5.

```cpp
GPIOA->ODR |= (1U << 5);
```

sets the PA5 output latch.

---

## Q2. Can I set an output through either `ODR` or `BSRR`?

Yes.

```cpp
GPIOA->ODR |= (1U << 5);
```

and:

```cpp
GPIOA->BSRR = (1U << 5);
```

can both set PA5 HIGH.

The important difference is that the first form normally performs a read-modify-write sequence, while `BSRR` performs the bit update through a single write.

For independent set/reset operations, `BSRR` is therefore preferable.

---

## Q3. Is atomicity the only difference between `ODR` and `BSRR`?

It is the most important practical difference for bit updates, but their interfaces are also different.

`ODR` represents the output latch and can be read or written as a register.

`BSRR` is a command-style register: writing bits into its lower half sets outputs, while writing bits into its upper half resets outputs.

---

## Q4. Does writing `BSRR` automatically change `ODR`?

Yes.

Both interfaces operate on the same GPIO output latch.

```cpp
GPIOA->BSRR = (1U << 5);
```

causes `ODR` bit 5 to become `1`.

```cpp
GPIOA->BSRR = (1U << 21);
```

causes `ODR` bit 5 to become `0`.

---

## Q5. Is there a `BSRR` equivalent for `IDR`?

No.

`IDR` represents input state. Software reads it; external hardware determines the input level.

You cannot "set an input bit" in the same sense that you set an output latch.

---

## Q6. What exactly is `0b11U`?

It is an unsigned binary integer literal.

```text
0b11U = binary 11 = decimal 3
```

It is useful as a two-bit mask.

For example:

```cpp
0b11U << 10
```

creates a mask covering bits 11:10.

---

## Q7. Why do we clear a field before setting a new value?

Because OR only turns bits on.

Suppose a two-bit field currently contains:

```text
10
```

and we want:

```text
01
```

Doing only:

```text
10 OR 01 = 11
```

produces the wrong value.

Therefore we first clear the field and then set the desired value.

---

## Q8. Why is `volatile` important for registers?

Because hardware can change register values independently of the compiler's view of program flow.

`volatile` forces requested accesses to actually occur.

It does not make the operation atomic or thread-safe.

---

## Q9. Can I write the whole `ODR` at once?

Yes, if the hardware register permits it:

```cpp
GPIOA->ODR = 0x20U;
```

But this replaces the complete output-latch value for the port, not only PA5.

If other GPIOA pins are also outputs, their values may be changed as well. A targeted `BSRR` write is usually safer when only one or several specific pins should change.

---

## Q10. Does `GPIOA->ODR` access ordinary RAM?

No.

It looks like normal C++ member access, but `GPIOA` points into the MCU peripheral address range. The load/store instruction generated by the CPU reaches hardware through the bus matrix.

---

## Q11. Why must GPIOA clock be enabled before accessing its registers?

The peripheral hardware requires its bus clock to operate. `RCC->AHB1ENR` controls whether the GPIOA peripheral receives that clock.

Peripheral initialization therefore normally begins with clock enable.

---

## Q12. Is one register one CPU register?

No.

A peripheral register such as `GPIOA->ODR` is a memory-mapped hardware register inside a peripheral.

CPU registers such as `R0`, `R1`, `SP`, `LR`, and `PC` belong to the ARM Cortex-M processor core itself.

They are different concepts even though both are called registers.

---

# Practical Rules to Remember

1. A peripheral register is a hardware interface exposed at a memory address.
2. The reference manual defines the meaning of every bit and field.
3. Enable the peripheral clock before configuring most STM32 peripherals.
4. Use masks to change only the bits you own.
5. For multi-bit fields, clear the old field before writing the new value.
6. Prefer symbolic CMSIS definitions instead of raw addresses and magic numbers.
7. Use `BSRR` for atomic GPIO set/reset operations.
8. `ODR` stores the requested GPIO output latch state.
9. `IDR` reports the current GPIO input state.
10. `volatile` prevents incorrect compiler optimization of hardware accesses, but does not provide synchronization or atomicity.

# Mini Self-Check

Before moving to the next topic, you should be able to explain:

- what memory-mapped I/O means;
- why `GPIOA->ODR` accesses hardware rather than ordinary RAM;
- how one GPIO register represents multiple pins;
- what `1U << 5` creates;
- why GPIO mode uses two bits per pin;
- why a field is cleared before a new value is OR'ed into it;
- the difference between `ODR`, `IDR`, and `BSRR`;
- why `BSRR` avoids the common read-modify-write race;
- what `volatile` guarantees and what it does not;
- why a peripheral clock must be enabled before using the peripheral.
