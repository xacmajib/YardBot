# I²C — Connecting Addressed Devices on a Shared Bus

This guide expands the [communication overview](communication-peripherals.md). Prerequisites: [GPIO](gpio.md), especially open-drain and pull-ups, plus [buses](buses.md). Target context: STM32F446RE and YardBot.

## 1. What You Need to Know Now

Understand physical wiring, open-drain behavior, addresses, transactions, and error handling. First use a driver/HAL through the platform layer; detailed register sequencing can follow once a single sensor exchange makes sense.

I²C can connect local sensors, EEPROMs, and other small peripherals. It does not imply that every distance or rain sensor uses I²C: the actual parts for YardBot still need selection.

## 2. Signals and Roles

I²C means Inter-Integrated Circuit. This introductory guide covers ordinary bidirectional Standard/Fast-mode operation.

| Signal/role | Meaning |
|---|---|
| SDA | Shared data line |
| SCL | Shared clock line |
| Controller | Starts transactions and generates clock timing |
| Target | Responds when addressed |
| GND | Common electrical reference, additional to the two signal lines |

Older documentation uses master/slave for controller/target. Controller is a protocol role, not necessarily a separate chip: STM32 can perform it using its I²C peripheral.

## 3. Physical Wiring: Shared, Not Crossed

| Connection | Where it goes |
|---|---|
| MCU SDA | SDA on each target |
| MCU SCL | SCL on each target |
| Common GND | GND on each device |
| SDA pull-up | SDA to compatible logic supply through a resistor |
| SCL pull-up | SCL to compatible logic supply through a resistor |

Power each device according to its module documentation. Two signal wires do not include power or ground.

Selecting open-drain on several GPIO pins does **not** connect them automatically. Wires/PCB traces create the shared electrical node. GPIO ports A/B/etc. do not determine which devices share a bus.

## 4. Why Open-Drain Matters

A participant can pull the shared line LOW or release it. The pull-up produces HIGH when everyone releases it. LOW wins if any participant pulls down.

This is not a command that switches every connected device on. It is the electrical behavior of the shared signal.

Never replace the normal shared open-drain bus with outputs that actively force HIGH against another participant's LOW.

External pull-ups must suit the bus voltage, capacitance, speed, and allowed sink current. Internal weak GPIO pull-ups are not a universal substitute. Check module schematics: several fitted pull-ups appear in parallel and reduce the effective resistance.

For example, two 4.7 kΩ pull-ups on one line give 2.35 kΩ. That arithmetic does not make either value automatically correct for a particular bus.

A module powered at 5 V may pull its SDA/SCL to 5 V. Verify compatibility or use a suitable bidirectional level shifter.

## 5. Addresses: Which Device?

In common 7-bit addressing, the controller sends a target address plus a separate read/write bit. Some address values are reserved; 128 bit combinations do not mean 128 usable ordinary targets.

Example invented setup:

| Device | Illustrative 7-bit address |
|---|---|
| Sensor A | 0x48 |
| Sensor B | 0x29 |

These are examples, not selected YardBot hardware or guaranteed sensor identities. Actual addresses come from the device datasheet, strap pins, or supported configuration.

Two same-address devices cannot be independently selected on one unchanged bus. Options include changing a supported address, using separate MCU buses, or selecting channels through an I²C multiplexer.

## 6. Device Address Versus Register Address

These are different things:

- **Device address:** which chip should respond?
- **Register index:** which setting or value within that chip?
- **MCU peripheral register address:** where the CPU configures its own I²C controller?

Suppose a fictional sensor at `0x48` has an identification register at `0x0F`. The MCU uses its own peripheral registers to arrange an external transaction that addresses chip `0x48` and requests register `0x0F`.

The external sensor register is not ordinary memory mapped into the CPU address space. The sensor's own protocol determines whether it even has register-indexed access.

## 7. A Transaction, Step by Step

A typical one-byte register read:

1. Controller issues START.
2. Sends target address with write direction; target ACKs.
3. Sends register index; target ACKs.
4. Issues repeated START without releasing ownership through STOP.
5. Sends target address with read direction; target ACKs.
6. Target sends one data byte; controller NACKs to finish reading.
7. Controller issues STOP.

During ordinary data bits, SDA stays stable while SCL is HIGH. START and STOP deliberately use SDA transitions while SCL is HIGH. Bytes go most-significant bit first, followed by an ACK/NACK clock.

ACK means the receiver pulls SDA LOW on the acknowledgment clock; NACK means it leaves SDA released. A final read NACK is normal, not necessarily an error.

This protocol summary follows [NXP UM10204](https://www.nxp.com/docs/en/user-guide/UM10204.pdf). The particular target datasheet defines its register index width, byte order, conversion delay, and supported transaction patterns.

## 8. Why Read Starts with a Write

The initial write often sets the sensor's internal register pointer. It does not necessarily change a configuration value.

An analogy: first tell a book reader “page 15,” then ask them to read that page. Sending the page number and receiving page contents serve different purposes.

Not every I²C target follows this register-pointer model. Do not impose it on a command-oriented device.

## 9. Address Shifting: A Common Software Trap

For the example 7-bit address `0x48`:

```cpp
constexpr unsigned address7 = 0x48U;
constexpr unsigned writeAddressByte = (address7 << 1U);       // 0x90
constexpr unsigned readAddressByte  = (address7 << 1U) | 1U;  // 0x91
```

This illustrates wire encoding, not a HAL call. Some APIs take `0x48`; others expect a left-shifted address and manage direction internally. Read the exact API contract. Do not shift an already shifted value.

Store addresses in one documented representation in application-facing code and convert once inside the platform adapter.

## 10. Configuring the STM32 Side

The hardware layer generally:

1. Selects an I²C instance and valid SCL/SDA pins.
2. Checks pin availability against board routing and other peripherals.
3. Enables the GPIO and I²C peripheral clocks.
4. Configures alternate function and open-drain behavior.
5. Verifies external pull-ups and electrical compatibility.
6. Configures timing using the actual peripheral clock.
7. Enables the peripheral and sets error/deadline handling.
8. Starts a transaction only when the driver is ready.

The peripheral, not a loop of GPIO writes, generates the normal bus waveform.

STM32 I²C peripheral generations differ. A tutorial for another family may use incompatible timing registers or receive sequences. For STM32F446RE use RM0390 and the matching HAL/LL implementation, plus relevant errata. This document deliberately does not provide an unverified register-level read routine.

## 11. Speed, Clock Stretching, and Waiting

Standard-mode and Fast-mode specify up to 100 kbit/s and 400 kbit/s respectively. These are bus signaling rates, not sensor sample rates or net payload throughput.

Addresses, register indices, acknowledgments, and other overhead consume bus time. A sensor may also need a separate conversion interval before its result is ready.

A target can hold SCL LOW to delay progress when clock stretching is supported. The controller needs to observe actual line state, and firmware must still enforce a deadline.

A good runtime separates “start measurement,” “wait until ready without blocking control,” and “read result” when the selected sensor protocol requires it.

## 12. Proposed Driver Contract

Illustrative API sketch, not existing firmware:

```cpp
enum class ReadStart { Started, Busy, InvalidArgument };

// Contract:
// - address7 is unshifted.
// - registerIndex is one byte for this example target protocol.
// - destination stays alive until completion or confirmed cancellation.
// - deadlineMs is a bounded transfer timeout.
// - StartReadRegister does not wait for the wire transaction.
ReadStart StartReadRegister(
    unsigned char address7,
    unsigned char registerIndex,
    unsigned char* destination,
    unsigned count,
    unsigned deadlineMs);
```

Completion must separately report success, NACK, timeout, or another bus error. Do not treat `Started` as valid sensor data.

The hardware driver handles the exchange. The sensor driver interprets bytes and checks freshness. `SensorManager` decides whether a reading is usable. Hardware-dependent code stays inside drivers/`Stm32Platform`, following the [architecture](../architecture.md).

## 13. Errors and Recovery

| Condition | Interpretation and response |
|---|---|
| Address NACK | Check address, power, wiring, readiness; do not invent a measurement |
| Data NACK | Device rejected a byte or cannot accept it; consult its protocol |
| Timeout | End/abort the operation safely and mark the reading unavailable |
| SDA stuck LOW | A device or wiring fault may hold the whole bus; diagnose ownership and device state |
| SCL stuck LOW | Check stretching, power, wiring, and device fault |
| ACK but implausible data | Check register, byte order, configuration, units, readiness, and identity |

ACK is not proof of correct measurement content, and basic I²C does not provide a universal payload checksum.

Use bounded retries and backoff, not infinite loops. Bus-clear clock pulses or peripheral resets require a deliberate, device-aware recovery routine; do not toggle wires blindly while another transaction/controller owns the bus. Prevent concurrent driver requests from interleaving.

In YardBot, stale or missing obstacle data must have an explicit safe-state policy. Never silently replace an error with a zero that looks like a valid reading.

## 14. UART Versus I²C in Practice

| Question | UART | I²C |
|---|---|---|
| How is the peer selected? | Normally dedicated connection | Address on a shared bus |
| Shared clock wire? | No | Yes |
| Data direction | Independent TX/RX possible | Shared SDA, one direction at a time |
| Common learning use | Terminal logs and commands | Read/configure a local sensor |
| Message meaning | Application protocol | Target-specific protocol above bus transactions |

I²C is generally convenient for short local connections. Long robot harnesses and motor noise need electrical design beyond choosing a protocol name.

## Key Questions and Answers

**Is I²C an intermediate register?** No. It is an external communication bus/protocol, operated by a peripheral that has its own registers.

**Does setting open-drain merge pins?** No. The actual wiring makes a shared bus.

**Why are pull-ups needed?** Released open-drain lines otherwise have no guaranteed HIGH state.

**Does the target address identify a register?** No. The chip address and its internal register index are separate.

**Does a target send data whenever it wants?** In this introductory controller-driven model, it replies within a controller-started transaction. A separate interrupt pin can announce that data is ready.

**Is every NACK bad?** No. The controller normally NACKs the final byte it reads.

**Is ACK proof that the data is fresh?** No. Freshness and meaning belong to sensor/application logic.

## Practice: One Sensor, Motor Power Disconnected

1. Select a real sensor and read its datasheet before wiring.
2. Record voltage, pull-up arrangement, address, and one documented read-only identity/status register if available.
3. Verify board pin routing and keep wires short.
4. Perform one bounded read and compare with the documented expected result.
5. Test a known unused ordinary target address; expect a handled failure.
6. Decode a measurement with the correct byte order, signedness, scale, and units.
7. Verify failures do not block the control loop or create apparently valid measurements.

Do not scan an unknown bus blindly: probe transactions can have device-specific side effects. Power down before changing wiring.

These are planned exercises; no sensor has been selected or tested by this documentation change.

## Mini Self-Check

- Explain what physically makes SDA HIGH.
- Explain why UART wiring is crossed but I²C wiring is shared by signal name.
- Distinguish three different address concepts from section 6.
- Describe the repeated START in a register read.
- Identify who ACKs the register index and who NACKs the final read byte.
- Convert 7-bit address 0x29 to write/read address bytes.
- Explain why a bus ACK cannot validate sensor units.
- Define what should happen when an operation exceeds its deadline.

Address exercise answer: write 0x52, read 0x53. Do not automatically pass those values to an API expecting an unshifted address.

## References and Next Steps

- [NXP UM10204](https://www.nxp.com/docs/en/user-guide/UM10204.pdf): normative bus behavior and electrical/timing requirements.
- [STM32F446 documentation](https://www.st.com/en/microcontrollers-microprocessors/stm32f446/documentation.html): RM0390, datasheet, and errata.
- The selected target's datasheet is required before real register operations.
- Revisit [GPIO open-drain](gpio.md), [UART](uart.md), and [interrupts](interrupt-controller.md).
