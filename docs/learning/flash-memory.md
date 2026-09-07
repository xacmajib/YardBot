# Flash Memory

## What it is

Flash is nonvolatile memory: it retains stored bits without power. In a typical MCU application, it holds machine instructions and read-only data. Flashing the board means programming that memory with a built firmware image. Building alone does not update the board.

Think of Flash as the robot's stored instructions. [RAM](ram.md) is its working space while those instructions run.

## From C++ to a running program

1. The compiler translates source files into object code.
2. The linker combines code and data and assigns addresses using a linker script.
3. A programmer such as ST-LINK writes the image into Flash.
4. After reset, startup code initializes the runtime and eventually calls `main()`.

Typical linker sections include `.text` for code and `.rodata` for read-only data. Initialized writable globals usually have initial values stored in Flash and runtime storage in RAM. Startup copies those values into RAM. Consequently, a writable initialized array can consume both Flash and RAM.

A `const` declaration does not by itself prove where an object lives: optimization, storage duration, and linker placement matter. Inspect the linker map for the actual result.

## Reading and writing are different

The CPU can normally fetch instructions directly from internal Flash. Changing Flash requires a programming procedure. Erasure operates on larger regions, often called sectors or pages, rather than arbitrary individual variables. Programming generally changes bits from 1 to 0; an erase restores them to 1.

Erase/program operations take time and have finite endurance. Do not use Flash as a continuously updated wheel counter or telemetry buffer. Depending on the device's Flash organization, operations can also stall instruction fetching. Plan persistent writes while motion is stopped.

## YardBot example

Firmware belongs in Flash. Current wheel speed belongs in RAM. A calibration value may be saved in a reserved Flash region when calibration finishes, then loaded into RAM at startup.

A future configuration record should include a version, length, and integrity check. Use a design that can retain a previous valid record if power fails during an update. Reserve the region in the linker layout so firmware cannot grow over it; choose erase boundaries from the device manual.

## Exercise

Once firmware exists, build a minimal LED program and inspect its map file. Find one function, one read-only string, and one initialized global. Record their sections and addresses. Change the global's initial value, rebuild, and explain why reflashing is required to change the startup value on the board.

Expected result: you can distinguish a firmware image's storage from the variables it creates at runtime.

## Check your understanding

- Why is saving an encoder count to Flash on every pulse a poor design?
- Why can initialized writable data use both memory types?
- What could happen if power fails halfway through a configuration update?

## Further reading

Use the [documentation index](README.md#how-to-use-the-hardware-documentation) to find RM0390's embedded Flash interface chapter. Check erase layout, programming conditions, and the datasheet's endurance limits before implementing writes.
