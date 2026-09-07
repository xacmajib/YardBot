# RAM

## What it is

RAM is writable working memory. Firmware uses it for changing values such as wheel speed, system state, communication buffers, and intermediate calculations. Ordinary SRAM does not preserve data through loss of power. After reset, do not assume an old value is valid, even if some physical bits happen to remain.

## How a C++ program uses RAM

| Area | Typical contents | Main concern |
|---|---|---|
| `.data` | Initialized writable globals and static variables | Initial values also need image storage |
| `.bss` | Zero-initialized globals and static variables | Startup clears this area |
| Stack | Function frames, saved context, many local variables | Deep calls and large locals consume space |
| Heap | Dynamically allocated objects | Allocation failure, fragmentation, and timing |

This is a typical embedded toolchain layout. The compiler can keep values in registers or optimize them away; not every local becomes a stack slot. The linker script and runtime determine the actual memory arrangement.

Stack storage has a lifetime. Returning a pointer to a local array leaves a pointer to storage whose lifetime has ended. A DMA transfer also needs its buffer to remain valid until hardware finishes using it.

## YardBot's memory policy

The architecture prohibits dynamic allocation after startup. Prefer objects with predictable lifetimes and fixed-capacity buffers. Some library operations, including growth of `std::vector` or `std::string`, can allocate indirectly.

For example, 256 samples stored as `std::uint16_t` require 512 bytes for the sample elements. Buffer metadata and other objects require additional space. Two such buffers allow acquisition and processing to use separate storage, but consume twice the sample memory.

## Sharing data with interrupts

An interrupt can update a value while the main loop is reading it. `volatile` does not make a multi-step operation atomic, protect a group of related fields, or provide a general synchronization mechanism.

For a consistent snapshot of left count, right count, and timestamp, use a deliberately designed synchronization method, such as a brief interrupt-masked copy in the platform layer. Preserve the previous interrupt state when restoring it. Keep that interval short enough to meet timing requirements. If using C++ atomics in an ISR, verify that the operations are lock-free on the target toolchain.

## Exercise

Inspect the linker's RAM usage. Add a fixed sample buffer that the application actually uses, then rebuild and compare sizes. Record static RAM usage and the separately reserved stack/heap space. Explain why a successful link does not prove that the deepest runtime call path fits on the stack.

Expected result: a small memory budget with room for interrupt context and worst-case call depth.

## Check your understanding

- What is wrong with returning the address of a local variable?
- Why might an apparently harmless logging call allocate memory?
- Why is a shared `volatile` counter increment not automatically safe?

## Further reading

See [Flash](flash-memory.md), [interrupts](interrupt-controller.md), and the memory organization material linked from the [documentation index](README.md#how-to-use-the-hardware-documentation).
