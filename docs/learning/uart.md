# UART — Serial Communication, One Byte at a Time

This guide expands the [communication overview](communication-peripherals.md). Prerequisites: [registers](registers.md), [GPIO](gpio.md), and [clock control](clock-control-hardware.md). Target context: STM32F446RE and YardBot.

## 1. What You Need to Know Now

You should be able to wire a compatible UART connection, explain an 8N1 frame, configure matching settings, send and receive bytes, and recognize errors. You do not need to memorize every register or implement a software UART.

UART is useful for YardBot diagnostics before motors work. Receiving motion commands can come later; a serial console is not a substitute for a physical motor-power disconnect.

## 2. Interface, Peripheral, Register, and Wire

UART means Universal Asynchronous Receiver/Transmitter. The hardware serializes outgoing data and reconstructs incoming data.

| Item | Role |
|---|---|
| Application | Decides what a message means |
| Driver/platform adapter | Manages configuration, buffers, and errors |
| UART peripheral | Generates and samples timed bits |
| Peripheral registers | Expose configuration, status, and data to the CPU |
| TX/RX pins and wires | Carry electrical signals between devices |
| Internal MCU bus | Carries CPU accesses to peripheral registers |

A register stores or exposes information; a bus transports it. Writing a UART data register does not directly set TX permanently HIGH or LOW. It supplies data that the peripheral transmits over time.

GPIO alternate-function mode connects the pin to the UART peripheral. Selecting alternate function alone does not configure or start UART.

## 3. Wiring and Electrical Compatibility

For a normal two-way logic-level connection:

| Device A | Device B |
|---|---|
| TX output | RX input |
| RX input | TX output |
| GND | GND |

For one-way logging, only the transmitter's TX, receiver's RX, and the common reference are needed. Power supplies still need correct independent wiring.

- Check both devices' allowed input and output voltages.
- A 5 V supply pin on an adapter does not establish its TX logic voltage.
- Do not connect two push-pull TX outputs together.
- MCU UART is not electrically compatible with RS-232.
- USB data wires cannot connect directly to UART pins: use a bridge.
- RS-485 adds different electrical signaling through a transceiver; it is not simply another UART setting.
- Keep initial jumper wires short and away from motor power wiring.

A Nucleo may route a UART through its onboard ST-LINK virtual COM bridge. Check the exact board manual, revision, and solder-bridge configuration before selecting pins or attaching another transmitter to the same line.

## 4. How a Byte Becomes a Frame

Consider conventional non-inverted logic-level UART configured as **8N1**:

- 8 data bits;
- No parity bit;
- 1 stop bit.

The line rests HIGH. A LOW start bit announces a new frame. Eight data bits follow, normally least-significant bit first, then a HIGH stop bit.

For ASCII `A`, the value is `0x41`, written in normal binary notation as `01000001`. Its data bits travel in this order:

| Frame position | Value |
|---|---|
| Start | 0 |
| d0 | 1 |
| d1 | 0 |
| d2 | 0 |
| d3 | 0 |
| d4 | 0 |
| d5 | 0 |
| d6 | 1 |
| d7 | 0 |
| Stop | 1 |

This distinction matters: how we write a binary number on paper is not necessarily its transmission order.

UART does not need a voltage transition between every pair of bits. Two consecutive zero bits simply keep the line LOW for two bit periods.

## 5. Why Both Ends Need Matching Settings

There is no shared clock wire. Each UART derives timing from its own local clock. The receiver detects the start and samples at expected times.

Both ends need compatible baud rate, data length, parity, stop-bit configuration, and signal polarity. Clock error must remain within the hardware's tolerance; clocks need not be mathematically identical.

At 115200 baud, ordinary binary UART carries 115200 line bits per second. With 8N1:

- each byte occupies 10 bit periods;
- ideal payload ceiling = 115200 / 10 = 11520 bytes/s;
- 100 bytes need about 8.68 ms on the wire.

This is a bandwidth limit, not CPU execution time. Interrupts and DMA can free the CPU but cannot make the wire faster.

## 6. UART Versus USART

USART adds synchronous operation to the asynchronous capability. An STM32 peripheral named USART can be used in UART-style asynchronous mode. Its name does not mean an extra clock wire is required in that mode.

Do not copy register sequences between unrelated STM32 families. Peripheral generations can use different data registers, flags, and flag-clearing rules.

## 7. Initialization Without Register Memorization

The platform layer generally:

1. Chooses the UART instance and valid TX/RX alternate-function pins.
2. Enables GPIO and peripheral clocks.
3. Configures pin alternate functions and appropriate electrical settings.
4. Configures baud rate using the actual peripheral clock.
5. Selects frame format and transmit/receive directions.
6. Configures interrupts or DMA if needed.
7. Enables operation and checks errors.

CPU frequency and peripheral frequency are not automatically the same. Changing the clock configuration can require recalculating UART timing.

The STM32 reference manual describes the USART configuration/status/data interface. The device datasheet supplies pin mappings and electrical limits; the board schematic supplies actual routing.

## 8. Bytes Are Not Yet Commands

UART can carry binary bytes or text. It does not inherently know strings, command boundaries, acknowledgments, or whether a motor actually stopped.

Example application protocol:

```text
PING\n
STOP\n
SPEED 100\n
```

Here `\n` denotes one newline byte. The parser, not UART, assigns meaning. Decide separately what the speed unit means and whether that command is allowed in the current robot state.

A receive callback may deliver half a command or several commands. Do not assume one callback equals one message. A transmitted string also does not automatically include a C++ null terminator.

For a first parser, define:

- a fixed maximum line length;
- how newline and optional carriage return are handled;
- rejection of unknown commands and invalid numeric ranges;
- incomplete-message timeout;
- overflow recovery, such as discarding until the next newline;
- explicit acknowledgments if the application needs them.

## 9. Polling, Interrupts, and DMA

| Approach | What the CPU does | Suitable learning stage |
|---|---|---|
| Polling | Checks status, possibly waiting | Isolated, bounded bring-up |
| Interrupts | Handles data-ready or completion events | Responsive runtime |
| DMA | Sets up memory transfers handled by hardware | Larger/continuous transfers |

Transmit-buffer space and physical transmission completion are different events. A byte accepted by the peripheral may still be waiting to leave the wire.

With interrupt/DMA transfers, keep the buffer valid and unchanged until completion. A pointer to a temporary local array is unsafe if the transfer outlives it.

Do not perform blocking logging inside the motor-control ISR. A fixed-size queue should have an explicit full policy: drop low-priority logs and count drops rather than stall control.

## 10. Example Platform Contract

Illustrative interface only; this is not an implemented repository API or complete firmware:

```cpp
enum class SendResult { Queued, QueueFull, InvalidSize };

class DiagnosticsPort {
public:
    // Copies bytes into an owned, fixed-capacity queue before returning.
    // Does not wait for physical transmission. No allocation after startup.
    SendResult TryWrite(const char* bytes, unsigned length);
};
```

Copying gives the caller a clear buffer-lifetime contract. The implementation still needs concurrency rules between the main loop, interrupts, and any DMA completion handlers.

Keep HAL handles/register accesses inside drivers and `Stm32Platform`, as required by the [architecture](../architecture.md).

## 11. Common Problems

| Symptom | Checks |
|---|---|
| No output | Power, common ground, crossed TX/RX, correct port/pins, peripheral enable |
| Unreadable text | Baud, frame format, actual peripheral clock, voltage levels |
| Missing bytes | Receive overrun, interrupt latency, buffer overflow, sender rate |
| Motor timing changes during logging | Blocking writes, formatting cost, queue policy |
| Occasional corruption | Noise, grounding, wiring, clock mismatch, electrical compatibility |

Parity can detect some errors; it is not a robust message checksum. Framing and overrun errors need explicit handling. For reliable application messages, consider length, checksum, sequence number, and acknowledgment according to the actual requirement.

## Key Questions and Answers

**Is UART just HIGH and LOW?** Physically yes, but timed framing gives those levels byte meaning.

**Does the CPU toggle each transmitted bit?** Not with hardware UART. It configures the peripheral and supplies data.

**Can both devices transmit together?** Yes, in ordinary full-duplex TX/RX wiring: each direction has its own wire.

**Does UART have an I²C-like target address?** Not in the basic point-to-point frame. Application addressing and specialized modes are separate topics.

**Does successful transmission prove the command ran?** No. Application-level acknowledgment is needed for that claim.

**Does DMA solve unlimited logging?** No. Wire bandwidth and buffer capacity remain finite.

## Practice: Motor Power Disconnected

1. Verify the serial connection using the board documentation or a compatible USB–UART adapter.
2. Send a startup line and one counter line per second at 115200, 8N1.
3. Confirm readable output in a terminal.
4. Receive `PING\n` and respond with `PONG\n`.
5. Test fragmented input, two commands together, and an overlong line.
6. Plan a bounded queue and show that overflow does not stall the control loop.

Expected observations are learning targets, not completed hardware tests.

## Mini Self-Check

- Explain why TX connects to RX.
- Describe every part of an 8N1 frame.
- Calculate the wire time of 50 bytes at 115200 baud.
- Explain why an idle HIGH line is not continuously receiving ones.
- Distinguish a UART register from the external wire.
- Explain why a receive callback does not define a message boundary.
- Describe an overrun and a queue-full policy.
- Explain why a UART STOP command cannot replace hardware motor disable.

Answers to the calculation: 500 bit periods, approximately 4.34 ms.

## References and Next Steps

- [STM32F446 documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f446/documentation.html): RM0390 USART chapter, device datasheet, and errata.
- [GPIO alternate functions](gpio.md) and [interrupts](interrupt-controller.md).
- Next: [I²C](i2c.md), where several addressed devices share the same signal wires.
