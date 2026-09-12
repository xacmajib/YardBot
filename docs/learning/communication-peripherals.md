# Communication Peripherals: UART, SPI, and I²C

## What they do

Communication peripherals turn bytes into electrical signals and reconstruct received bytes. Firmware still needs a message format, validation, timeouts, and recovery rules. A successful byte transfer does not prove a command is meaningful or a sensor value is fresh.

| Interface | Common signals, plus ground | Clocking | Typical use |
|---|---|---|---|
| UART | TX, RX | Each endpoint uses its own baud clock | Diagnostic console |
| SPI | SCK, MOSI, MISO, chip select | Controller supplies a clock | Sensors and external memory |
| I²C | SCL, SDA, with pull-ups | Controller supplies clock; stretching may occur | Addressed sensors on a shared bus |

For step-by-step theory, examples, Q&A, and exercises, continue with the dedicated [UART](uart.md) and [I²C](i2c.md) guides.

## UART

UART is asynchronous: there is no shared clock wire. Both ends agree on baud rate, data bits, parity, and stop bits. Connect one endpoint's TX to the other's RX and use compatible voltage levels and a common reference ground.

With 115200 baud and 8N1 framing, each 8-bit byte uses ten line bits: one start, eight data, and one stop. The ideal payload ceiling is therefore 11,520 bytes per second before application overhead or gaps.

MCU logic-level UART is not electrically interchangeable with RS-232. USB also requires an appropriate bridge; a UART pin is not a USB data pin. On a Nucleo, verify the ST-LINK virtual COM routing in the board documentation before choosing pins.

For YardBot, begin with short diagnostic messages. Use a bounded queue so slow output cannot block motor control. Handle receive overruns and partial messages.

## SPI

The controller selects a peripheral with chip select and generates SCK. MOSI carries controller output; MISO carries peripheral output. A common full-duplex transfer shifts data in both directions at once, so reading may require transmitting dummy bytes.

Both endpoints must agree on clock polarity and phase (CPOL and CPHA), bit order, word length, and allowable speed. The peripheral datasheet defines command bytes and chip-select timing. SPI itself does not provide a universal acknowledgment or message checksum.

For a future SPI sensor, check its device-identification register before trusting measurements. A wrong mode can produce plausible-looking corrupt bytes.

## I²C

I²C uses addressed transactions on shared SDA and SCL lines. Devices normally pull the lines low and release them for the pull-ups to produce a high level. Pull-up resistance, bus capacitance, and speed determine whether edges meet timing requirements.

A transaction uses START, address and direction, data with ACK/NACK responses, and STOP. Reading a sensor register often involves a write of the register index followed by a repeated START and a read; follow the sensor protocol.

A 7-bit device address and the shifted value expected by some software APIs are different representations. Check the API convention instead of shifting repeatedly. Two devices with the same fixed address cannot be independently addressed on one unmodified bus.

## Blocking, interrupts, and DMA

Polling can be convenient for an isolated bring-up test. Interrupts allow event-driven transfers; DMA moves larger buffers with less CPU copying. All approaches need timeouts and error handling. YardBot's runtime must stay non-blocking and treat missing or stale sensor data explicitly.

## Exercise

With motor power disconnected, send a short UART startup message and a periodic counter. Confirm baud settings and readable output. Estimate transmission time from message length. Then design a maximum message size and queue-full policy that preserves control timing.

Expected result: diagnostics have a known bandwidth budget rather than unlimited printing.

## Check your understanding

- Why does UART need matching baud rates?
- Why might an SPI read require a write at the same time?
- What supplies the high level on I²C?
- What should YardBot do when a sensor never completes a transaction?

## Further reading

See [buses](buses.md), [interrupts](interrupt-controller.md), and the USART, SPI, and I²C chapters accessible through the [documentation index](README.md#how-to-use-the-hardware-documentation). Use the selected sensor's datasheet for its transaction format.
