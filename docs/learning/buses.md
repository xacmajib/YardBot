# Buses

## What they are

A bus carries transactions between hardware blocks. A transaction identifies an address, transfers data, and specifies an operation such as read or write. Inside an MCU, buses connect the CPU, memories, and peripherals.

An internal bus is different from a board-level serial connection such as I²C. Both move information, but operate at different levels of the system.

## Memory-mapped peripherals

Some addresses refer to RAM. Other addresses refer to peripheral registers. A register is a hardware interface that may hold configuration, report status, or accept data.

For example, a driver can write a timer's compare register to change PWM duty. The address is not ordinary storage: a write changes hardware behavior. Likewise, reading or writing a status register can have side effects. Use the documented access procedure; a generic read-modify-write sequence is not appropriate for every register.

```text
CPU or DMA -> internal interconnect -> RAM
                                  -> Flash interface
                                  -> peripheral bridge -> timer/UART/etc.
```

The drawing is conceptual rather than the exact chip block diagram.

## AHB, APB, and DMA

STM32 documentation uses AHB for higher-throughput internal connections and APB for peripheral connections. A bridge connects bus domains. These domains may run at different clock frequencies.

DMA means direct memory access: hardware transfers data without the CPU copying each item. For example, an ADC can request that DMA place conversion results into a RAM buffer. The CPU still configures the transfer, manages buffer ownership, and handles completion or errors.

CPU and DMA activity can compete for shared resources. DMA reduces CPU work but does not make bandwidth unlimited or guarantee that every transaction has constant latency.

## YardBot example

`Diagnostics` prepares a bounded transmit buffer. A platform driver starts UART transmission through DMA. Until completion, the application must not reuse or modify the bytes being transmitted. A second buffer or explicit busy state can enforce ownership.

## Common mistakes

- Accessing a peripheral before enabling its clock.
- Assuming the CPU clock equals every bus and peripheral clock.
- Treating hardware status bits like normal C++ variables.
- Reusing a DMA buffer before completion.
- Assuming every peripheral supports every DMA stream or channel.

## Exercise

Find the MCU block diagram and choose a timer and a UART. Identify their bus domains and clock-enable controls. Draw the data path for UART transmission from a RAM buffer, first with CPU copying and then with DMA.

Expected result: you can explain which work DMA removes and which responsibilities remain in software.

## Check your understanding

- Why can a write to a memory address change a pin waveform?
- What does a peripheral bridge do?
- Why must DMA buffer ownership be explicit?

## Further reading

Read [clocks](clock-control-hardware.md) and [communications](communication-peripherals.md). Locate the system architecture, memory map, and DMA chapters through the [documentation index](README.md#how-to-use-the-hardware-documentation).
