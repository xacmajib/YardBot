# MCU Fundamentals

This module covers the basic concepts required before starting low-level embedded programming on the STM32F446RE. The goal is to understand what a microcontroller is, how it differs from a general-purpose processor and a development board, how its memory is organized, and why embedded software is often designed differently from desktop software.

## 1. What Is a Microcontroller?

A **microcontroller (MCU)** is a small computer integrated into a single chip.

It usually contains:

- a CPU core;
- Flash memory;
- RAM;
- buses;
- GPIO;
- timers;
- communication peripherals such as UART, SPI, and I²C;
- ADC/DAC or other analog peripherals;
- interrupt controller;
- clock-control hardware;
- watchdogs and other system peripherals.

A simplified view:

```text
+---------------------------------------------------+
|                  Microcontroller                  |
|                                                   |
|   +---------+      +---------+      +---------+   |
|   |   CPU   |<---->|  buses  |<---->| memory  |   |
|   +---------+      +---------+      +---------+   |
|                         |                         |
|                         v                         |
|        +--------------------------------+         |
|        | peripherals                    |         |
|        | GPIO / timers / UART / ADC ... |         |
|        +--------------------------------+         |
+---------------------------------------------------+
```

Unlike a desktop computer, a microcontroller is normally designed to perform a small set of dedicated tasks directly connected to hardware.

Examples:

- control a motor;
- read sensors;
- manage a battery;
- control a washing machine;
- operate a drone or robot;
- monitor a temperature sensor;
- communicate with another controller.

For YardBot v0.1, the STM32F446RE is the MCU responsible for controlling motors, encoders, LEDs, and basic sensors.

---

## 2. MCU vs CPU

A **CPU** is primarily the processor that executes instructions.

A **microcontroller** contains a CPU core plus memory and peripherals on the same chip.

Conceptually:

```text
CPU:

+-------------+
| processor   |
+-------------+
      |
      v
external RAM / storage / controllers / peripherals
```

```text
MCU:

+--------------------------------------+
| CPU + Flash + RAM + GPIO + timers... |
+--------------------------------------+
```

A desktop or laptop CPU is normally part of a much larger system and depends heavily on external components.

An MCU is designed to be much more self-contained.

### Important distinction

The STM32F446RE contains an ARM Cortex-M4 CPU core, but the Cortex-M4 itself is not the complete STM32F446RE microcontroller.

```text
STM32F446RE
    |
    +-- Cortex-M4 CPU core
    +-- Flash
    +-- SRAM
    +-- GPIO
    +-- timers
    +-- UART/SPI/I²C
    +-- ADC
    +-- RCC
    +-- DMA
    +-- other peripherals
```

---

## 3. MCU vs Development Board

A microcontroller is a chip.

A development board is a complete PCB that contains the MCU plus supporting hardware.

For example:

```text
STM32F446RE     = microcontroller
NUCLEO-F446RE   = development board containing STM32F446RE
```

The NUCLEO-F446RE provides much more than the MCU itself:

- STM32F446RE MCU;
- power circuitry;
- USB connection;
- onboard ST-LINK debugger/programmer;
- clock-related components;
- reset button;
- user button;
- user LED;
- Arduino-compatible headers;
- ST morpho headers;
- convenient access to MCU pins.

Simplified:

```text
+----------------------------------------+
| NUCLEO-F446RE development board       |
|                                        |
|   +------------------+                 |
|   | STM32F446RE MCU  |                 |
|   +------------------+                 |
|                                        |
|   ST-LINK / USB / LED / buttons /      |
|   power supply / headers / connectors  |
+----------------------------------------+
```

### Why start with a development board?

Because it removes many hardware problems that would otherwise have to be solved immediately.

Instead of designing a custom PCB, USB programmer connection, power supply, and debugging interface, we can focus on learning firmware.

Later, the same MCU or a similar one can be placed on a custom YardBot controller PCB.

---

## 4. What Does the CPU Core Do?

The CPU core executes machine instructions.

At a high level it repeatedly performs operations such as:

```text
fetch instruction
      |
      v
decode instruction
      |
      v
execute instruction
      |
      v
next instruction
```

It performs tasks such as:

- arithmetic;
- comparisons;
- branches;
- memory reads/writes;
- register operations;
- function calls;
- interrupt handling.

In C++:

```cpp
counter++;
```

is ultimately translated by the compiler into CPU instructions.

The CPU itself does not know what a C++ class, `std::array`, or function name is. It executes machine instructions produced by the compiler and linker.

---

## 5. MCU Memory

For now, the two most important memory types are:

- Flash;
- RAM.

They have different purposes.

---

## 6. Flash Memory

Flash is **non-volatile** memory.

This means its contents remain stored after power is removed.

The firmware program is normally stored in Flash.

Examples of things commonly stored there:

- machine code;
- constant data;
- interrupt vector table;
- initial values for initialized global/static variables.

Conceptually:

```text
Power OFF
   |
   v
Flash still contains firmware
```

When we "flash the board", we write the compiled firmware image into the MCU's Flash memory.

---

## 7. RAM

RAM is **volatile** memory.

Its contents are lost when power is removed or the MCU is reset, depending on the exact memory region and reset type.

RAM is used for runtime data such as:

- local variables;
- stack;
- global/static variables that change during execution;
- buffers;
- runtime state;
- heap, if dynamic allocation is used.

Conceptually:

```text
Power ON:
RAM contains runtime state

Power OFF:
RAM contents are lost
```

---

## 8. Flash vs RAM

A useful simplified comparison:

| Property | Flash | RAM |
|---|---|---|
| Keeps data without power | Yes | No |
| Stores firmware code | Usually yes | Usually no |
| Used for runtime variables | Limited/specific cases | Yes |
| Writable during normal execution | Possible but special/slower | Yes |
| Capacity on MCU | Limited | Usually even more limited |

A common mental model is:

```text
Flash -> program and permanent data
RAM   -> temporary runtime state
```

This model is simplified but useful at the beginning.

---

## 9. Where Variables Live

Different C/C++ objects can end up in different memory regions.

Examples:

```cpp
int global_counter = 10;
static int state = 3;
const int limit = 100;

void foo()
{
    int local_value = 5;
}
```

Very roughly:

- program code -> Flash;
- constants -> often Flash;
- initialized global/static variables -> runtime copy in RAM, initial value stored in Flash;
- zero-initialized global/static variables -> RAM, usually `.bss`;
- local automatic variables -> usually stack;
- dynamically allocated objects -> heap.

The exact placement is determined by the compiler, linker, linker script, ABI, and optimization.

---

## 10. Why Initialized Static Data Uses Both Flash and RAM

Consider:

```cpp
int counter = 42;
```

`counter` must contain `42` after startup, but it must also be writable while the program runs.

Therefore:

```text
Flash contains initial value 42
             |
             | startup copies it
             v
RAM contains runtime variable counter
```

The startup code copies the initialized data section from Flash to RAM before `main()` begins.

This is one of the tasks performed during MCU startup.

---

## 11. Why Zero-Initialized Data Does Not Need to Be Stored as Thousands of Zeros in Flash

Consider:

```cpp
static uint8_t buffer[4096]{};
```

The program needs 4096 zeroed bytes in RAM after startup.

It would be wasteful to store 4096 zero bytes in the firmware image just to copy them from Flash to RAM.

Instead, the linker places such data into a section commonly called `.bss`.

The firmware only needs to describe the RAM range that must be cleared.

During startup:

```text
.bss start address
      |
      v
[ RAM region ] <- fill with zero
      ^
      |
.bss end address
```

This reduces firmware image size.

---

## 12. Limited Resources in Embedded Systems

Desktop applications often run with:

- gigabytes of RAM;
- large storage devices;
- powerful CPUs;
- virtual memory;
- operating-system services.

An MCU may instead have:

- tens or hundreds of kilobytes of RAM;
- limited Flash;
- limited CPU frequency;
- no virtual memory;
- strict power limits;
- strict timing requirements.

This changes how software is designed.

For example, on a desktop it may be acceptable to create large temporary containers or allocate memory frequently.

In embedded firmware, the same approach can cause:

- RAM exhaustion;
- unpredictable execution time;
- fragmentation;
- missed real-time deadlines;
- unstable behavior after long uptime.

---

## 13. Predictability Matters

Embedded software is often expected to run continuously for months or years.

A system can be considered bad even if it works correctly 99.9% of the time but occasionally pauses unpredictably or runs out of memory.

This makes predictability a major design goal.

We often prefer:

```text
known memory usage
known execution time
known maximum latency
known failure behavior
```

over code that is merely convenient.

For YardBot, predictability will matter especially for:

- motor control loops;
- encoder processing;
- safety logic;
- watchdog handling;
- obstacle detection.

---

## 14. Static Memory Allocation

Static allocation means memory requirements are determined before or during program startup and remain fixed.

Examples:

```cpp
std::array<uint8_t, 128> buffer{};
```

```cpp
static SensorData samples[32];
```

```cpp
MotorController left_motor;
MotorController right_motor;
```

Advantages include:

- predictable memory usage;
- no heap fragmentation;
- deterministic allocation behavior;
- easier memory analysis;
- easier failure reasoning.

The cost is reduced flexibility.

---

## 15. Dynamic Memory Allocation

Dynamic allocation obtains memory at runtime from a memory allocator, usually from the heap.

Examples:

```cpp
int* value = new int{42};
delete value;
```

or:

```cpp
void* memory = malloc(128);
free(memory);
```

Dynamic allocation is not inherently forbidden in embedded systems.

However, it introduces additional problems that may be undesirable in long-running or real-time firmware.

---

## 16. Heap Fragmentation

Suppose the heap initially looks like this:

```text
[              free memory              ]
```

After several allocations:

```text
[A][B][C][D][E]
```

Then some blocks are released:

```text
[A][ free ][C][ free ][E]
```

There may be enough total free memory for a new object but not enough **contiguous** free memory.

Example:

```text
free block 1 = 40 bytes
free block 2 = 40 bytes

total free  = 80 bytes

request = 60 contiguous bytes
```

The allocation can still fail.

This is fragmentation.

Important correction:

> Fragmentation is not simply "the program used the heap too many times". It is the creation of free blocks arranged in a way that cannot satisfy future contiguous allocation requests efficiently.

---

## 17. Why Dynamic Allocation Is Often Restricted

Common reasons include:

### 1. Allocation failure

The heap is finite.

```cpp
new Object
```

cannot magically create more RAM.

### 2. Fragmentation

Long-running allocate/free patterns can make memory usage harder to predict.

### 3. Non-deterministic execution time

The allocator may need to search internal structures or coalesce memory blocks.

### 4. Harder failure handling

If allocation fails during a critical motor-control operation, the firmware needs a safe recovery strategy.

### 5. Harder testing

It is more difficult to prove the worst-case memory behavior of a highly dynamic system.

For this reason YardBot v0.1 currently follows a useful rule:

> No dynamic memory allocation after startup.

This still allows us to use modern C++ while keeping runtime memory behavior predictable.

---

## 18. Stack

The stack is a RAM region commonly used for:

- function call state;
- return addresses;
- saved registers;
- local automatic variables;
- temporary compiler-generated data.

Example:

```cpp
void calculate()
{
    int x = 10;
    int y = 20;
}
```

`x` and `y` may be stored on the stack, although the compiler may keep them in CPU registers or optimize them away.

Function calls conceptually create stack frames:

```text
higher addresses
+------------------+
| caller frame     |
+------------------+
| function frame   |
+------------------+
| nested call      |
+------------------+
lower addresses
```

Exact stack direction and frame layout are architecture/ABI-specific.

---

## 19. Stack Overflow

The stack has a finite size.

It can overflow due to:

- very deep call chains;
- recursion;
- very large local arrays;
- many nested interrupts;
- insufficient configured stack size.

Example of dangerous embedded code:

```cpp
void process()
{
    uint8_t temporary_buffer[50000];
}
```

On a small MCU this can consume a large percentage of available RAM or overflow the stack entirely.

Unlike a desktop OS, there may be no convenient guard page that safely terminates only the offending process.

A stack overflow can corrupt unrelated memory and produce very confusing failures.

---

## 20. Heap vs Stack

A simplified comparison:

| Stack | Heap |
|---|---|
| Automatic lifetime | Explicit/dynamic lifetime |
| Usually very fast allocation | Allocator required |
| Naturally reclaimed on function return | Must be managed explicitly or by RAII containers |
| Limited size | Also limited size |
| Can overflow | Can fragment / exhaust |

Neither is "good" or "bad" by itself.

The important embedded question is whether memory use is bounded and predictable.

---

## 21. Buses

The CPU, memory, and peripherals need a communication path.

These internal communication paths are called **buses**.

Conceptually:

```text
               +------ Flash
               |
CPU <---- buses+------ SRAM
               |
               +------ GPIO
               |
               +------ timers
               |
               +------ UART
```

When the CPU accesses:

```cpp
GPIOA->ODR
```

it performs a memory access that travels through the MCU bus system to the GPIO peripheral.

The STM32F446RE uses several buses and bus domains, including AHB and APB buses.

This is why peripheral clock registers contain names such as:

```cpp
RCC->AHB1ENR
RCC->APB1ENR
RCC->APB2ENR
```

Different peripherals are connected to different buses.

---

## 22. Peripherals

A peripheral is a hardware block dedicated to a specific function.

Examples:

### GPIO

Controls digital pins.

### Timer

Counts clock ticks and can generate accurate timing, PWM, capture external events, or count encoder pulses.

### UART

Transmits and receives serial bytes.

### SPI

Provides synchronous communication with external devices.

### I²C

Provides a shared two-wire communication bus.

### ADC

Converts an analog voltage to a digital number.

### DMA

Moves data between peripherals and memory with reduced CPU involvement.

The CPU configures these peripherals through registers, but the peripheral can often continue operating independently afterward.

---

## 23. Why Peripherals Are Important

A beginner may initially imagine firmware as:

```cpp
while (true)
{
    manually_check_everything();
    manually_toggle_everything();
}
```

But a major strength of microcontrollers is that hardware peripherals can perform repetitive work without constant CPU intervention.

For example:

```text
CPU configures timer once
        |
        v
timer generates PWM continuously
        |
        v
motor driver receives PWM
```

The CPU does not need to manually toggle the GPIO for every PWM edge.

This becomes essential for reliable embedded design.

---

## 24. Basic MCU Architecture

A useful simplified mental model is:

```text
                    +----------------+
                    |    CPU core    |
                    +-------+--------+
                            |
                            v
                 +----------+----------+
                 |     internal buses   |
                 +--+--------+--------+-+
                    |        |        |
                    v        v        v
                 Flash      RAM   Peripherals
                                   |
                    +--------------+-------------+
                    |              |             |
                   GPIO          timers       UART/SPI
```

The CPU executes instructions.

Memory stores code and data.

Buses connect the components.

Peripherals interact with the outside world or perform specialized hardware tasks.

This simple model is enough to understand most of the topics that follow.

---

## 25. Development Flow on an MCU

At a high level:

```text
C++ source code
      |
      v
compiler
      |
      v
object files
      |
      v
linker + linker script
      |
      v
firmware image
      |
      v
Flash MCU
      |
      v
reset/startup
      |
      v
main()
```

During execution:

```text
CPU executes code from firmware
      |
      +--> reads/writes RAM
      |
      +--> accesses peripheral registers
      |
      +--> reacts to interrupts
```

This connects the software toolchain to the physical MCU.

---

# Key Questions and Answers

## Q1. Is a microcontroller just a small CPU?

No.

A CPU core is only one part of a microcontroller.

An MCU combines the processor with memory, timers, GPIO, communication interfaces, interrupt hardware, and other peripherals on one chip.

---

## Q2. Is the NUCLEO-F446RE the microcontroller?

No.

The NUCLEO-F446RE is the development board.

The STM32F446RE mounted on it is the microcontroller.

---

## Q3. Why use a Nucleo board instead of buying the STM32 chip directly?

Because the board already solves many practical hardware problems:

- power supply;
- programming/debugging;
- USB connection;
- access to pins;
- buttons and LEDs;
- supporting components.

That allows us to learn firmware before designing a custom PCB.

---

## Q4. What happens to firmware after power is removed?

It remains in Flash because Flash is non-volatile.

When power returns, the MCU can start executing the firmware again.

---

## Q5. What happens to normal runtime RAM after power is removed?

Its contents are lost.

The startup process recreates the required initial runtime state when the MCU starts again.

---

## Q6. Why does an initialized global variable need an initial value in Flash if the variable itself lives in RAM?

Because RAM loses its contents.

The firmware image stores the initial value in Flash, and startup code copies it into the RAM location before normal program execution.

---

## Q7. Why not store thousands of zeros in Flash for zero-initialized variables?

Because that would waste firmware space.

The linker records a `.bss` RAM range, and startup code simply clears that region to zero.

---

## Q8. Why is dynamic allocation more dangerous in embedded than on a desktop?

Because RAM is much more limited and firmware often needs predictable behavior for very long periods.

Dynamic allocation can introduce fragmentation, failure cases, and unpredictable allocation time.

---

## Q9. Does heap fragmentation mean there is no free memory left?

Not necessarily.

There may be enough free memory in total, but it can be split into blocks too small to satisfy a larger contiguous allocation request.

---

## Q10. Should dynamic allocation never be used in embedded systems?

No.

That rule would be too absolute.

Some embedded systems use dynamic allocation successfully. The decision depends on the product, allocator, timing requirements, lifetime model, available RAM, and safety constraints.

For YardBot v0.1, avoiding runtime allocation is a deliberate simplification that improves predictability.

---

## Q11. Is every local variable stored on the stack?

No.

The compiler can keep variables in CPU registers, optimize them away, or otherwise transform the implementation.

The stack is the normal conceptual storage model for automatic local state, but source code does not directly dictate the exact final placement.

---

## Q12. Why can a large local array be dangerous?

Because it can consume a large part of the finite stack and cause stack overflow.

In embedded firmware, large buffers are often allocated statically or placed deliberately in known RAM regions instead.

---

## Q13. What is the relationship between buses and registers?

Peripheral registers are memory-mapped into the MCU address space.

When the CPU reads or writes a peripheral register, the access travels through the internal bus system to the peripheral hardware.

---

## Q14. Why use a timer instead of toggling a GPIO manually for PWM?

Because the timer can generate accurate hardware timing independently of the main CPU execution loop.

This reduces CPU load and avoids software timing jitter.

---

## Q15. What are the four basic blocks I should imagine inside an MCU?

For the first learning stage:

```text
CPU core
memory
buses
peripherals
```

This is deliberately simplified, but it is an excellent starting mental model.

---

# Practical Rules to Remember

1. An MCU is a complete embedded computer on a chip, not only a CPU.
2. A development board is not the same thing as the MCU mounted on it.
3. Flash stores firmware and keeps its contents without power.
4. RAM stores changing runtime state and is limited.
5. Initialized writable data commonly has an initial copy in Flash and a runtime copy in RAM.
6. Zero-initialized static data is usually represented by `.bss` and cleared during startup instead of being stored as zeros in Flash.
7. Stack and heap both consume finite RAM.
8. Embedded design values bounded and predictable resource usage.
9. Dynamic allocation is not forbidden, but it must be justified carefully.
10. Hardware peripherals should perform work that does not need constant CPU intervention.
11. Buses connect the CPU to memory and peripherals.
12. Registers are the software-visible interface to peripheral hardware.

# Mini Self-Check

Before moving on, you should be able to explain:

- what a microcontroller is;
- the difference between MCU and CPU;
- the difference between STM32F446RE and NUCLEO-F446RE;
- the difference between Flash and RAM;
- why initialized global/static data may use both Flash and RAM;
- why `.bss` does not need thousands of zero bytes stored in Flash;
- why MCU resource limitations influence software architecture;
- the difference between static and dynamic allocation;
- what heap fragmentation means;
- why predictable memory usage matters;
- what the stack is used for;
- what can cause stack overflow;
- what internal buses do;
- what a peripheral is;
- why timers, DMA, UART, and similar peripherals reduce CPU work;
- the basic MCU model: CPU core + memory + buses + peripherals.
