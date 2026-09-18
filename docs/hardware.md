# YardBot v0.1 Hardware Foundation

**Status:** Selected design baseline; not yet purchased or bench-validated.

**Research date:** 2026-09-11.

**Scope:** One NUCLEO-F446RE, two driven wheels and a passive caster. Initial operation is on a dry, level hard surface under supervision. Grass, slopes, weatherproofing and unattended operation are not established capabilities.

## 1. Selected components

Quantities below are for one robot. Manufacturer links provide specifications and drawings; availability, shipping and local prices must be checked before ordering.

| Item | Selection | Compatibility and purchase status |
|---|---|---|
| Controller, 1 | [NUCLEO-F446RE](https://www.st.com/en/evaluation-tools/nucleo-f446re.html) | Existing architecture choice; confirm actual MB1136 board revision. No additional application controller. |
| Chassis, 1 | Fabricated 200 × 180 × 3 mm aluminum base plate | Selected mechanical approach, not an off-the-shelf kit. Two opposed motors at a common axle and one rear swivel caster; fabrication drawing and caster SKU remain open. |
| Motor brackets, 1 pair | [Pololu 2676, 25D brackets](https://www.pololu.com/product/2676) | Match the selected motor diameter. Use the supplied motor screws; check insertion depth. Do not order discontinued bracket 1569. |
| Wheels, 1 pair | [Pololu 3691, 80 × 10 mm multi-hub wheels](https://www.pololu.com/product/3691) | Use included **4 mm** inserts, not the 3 mm inserts. Verify retention and clearance in the mechanical mock-up. |
| Motors, 2 | [Pololu 4886, 75:1 LP 12 V 25D with 48 CPR encoder](https://www.pololu.com/product/4886) | Select this exact **LP** version; MP/HP substitutions require recalculation. |
| Drivers, 2 | [Pololu 4035, DRV8874 carriers](https://www.pololu.com/product/4035) | One independent H-bridge per motor; 3.3 V control. Selected for sustained-current margin. |
| Encoder buffer, 1 | [TI SN74LVC14A](https://www.ti.com/lit/gpn/sn74lvc14a) | At 3.3 V, accepts inputs up to 5.5 V. Four gates translate encoder A/B; package and adapter PCB remain open. Do not substitute a generic 74HC14. |
| Distance, 1 | [Pololu 3415 VL53L1X carrier](https://www.pololu.com/product/3415) | Power carrier VIN at 3.3 V; I²C logic then matches STM32. Includes sensor regulator and bus level shifting. |
| Rain, 1 | [Hydreon RG-9](https://rainsensors.com/wp-content/uploads/sites/3/2020/07/2020.07.16-rg-9_instructions.pdf) | Optical rain-presence detector; use J1 power and open-collector OUT. Supplier, mounting and budget remain open. |
| Battery, 1 | Factory-assembled **8-cell NiMH**, 9.6 V nominal, approximately 2 Ah | Selected chemistry/cell count; exact pack and matching smart charger unresolved. Require pack specification supporting at least 3 A continuous discharge and a maximum disconnected-from-charger voltage no greater than 12 V. |
| Logic DC/DC, 1 | [Pololu D24V22F5, 2858](https://www.pololu.com/product/2858) | 5 V buck, up to 36 V input; usable across proposed battery range. Allocate only 0.5 A initially, well below its thermally dependent ampere-scale capacity. |
| Wiring/protection | Fuse and holder, master switch, latching motor disconnect, locking connectors, insulated standoffs, capacitors, resistors | Required parts, not optional extras. Exact ratings/SKUs and transient suppression are purchasing gates below. |

This chassis is intentionally a buildable plate assembly rather than an assumed fit to a generic TT-motor kit. Leave space for both roughly 69 mm-long motor/encoder bodies, cable bends, the battery and the full Nucleo including ST-LINK. Mount the battery low, electronics on insulated standoffs, and adjust caster height to keep the deck level. Target total mass is **at most 1 kg**, subject to measured drive current and traction. Final hole positions, wheel track and caster clearance require a scale layout before drilling.

## 2. Motor and driver sizing

At 12 V, motor 4886 is specified at **75 rpm and 60 mA no load**, with extrapolated **0.9 A stall current** and 7.1 kg·cm stall torque. Its actual ratio is approximately 74.83:1. The encoder yields 48 counts per motor revolution counting both edges of both channels, or approximately **3591.84 counts per wheel revolution**. These are manufacturer figures, not measured loaded performance. See the [motor datasheet and performance curves](https://www.pololu.com/file/0J1829/pololu-25d-metal-gearmotors.pdf).

Derived planning values:

- Winding resistance estimate: `12 V / 0.9 A = 13.3 ohm`.
- At the 12 V pack ceiling: two simultaneous stalls draw approximately `2 × 0.9 = 1.8 A` before tolerances and transients.
- At nominal 9.6 V: approximately 60 rpm and `pi × 0.080 × 60 / 60 = 0.25 m/s` unloaded. Loaded speed will be lower. Begin at a commanded limit of 0.10 m/s.
- Budget a 25% stall-current allowance: **1.125 A per channel**, **2.25 A total**. This is a design allowance, not a guaranteed motor tolerance.

The selected carrier supports **2.1 A continuous in the manufacturer's room-temperature, open-air test**, giving `2.1 / 1.125 = 1.87` times the design stall allowance per channel. Its **6 A chip peak rating is not a continuous rating**. Enclosure temperature and PWM still require verification. The 4.5–37 V driver supply range covers this battery. [Carrier thermal data](https://www.pololu.com/product/4035).

Configure each driver in PH/EN mode: PMODE to GND, PWM to EN and direction to PH. SLEEP low makes outputs high impedance; EN low while awake brakes. Pull SLEEP down externally with 10 kohm at each carrier. Pull each FAULT up to 3.3 V with 10 kohm. [DRV8874 datasheet](https://www.ti.com/lit/ds/symlink/drv8874.pdf).

Set a provisional hardware current ceiling near **1.2 A per motor**, then verify it with a current-limited bench supply. On this carrier, VREF is fed from SLEEP through 10 kohm; adding approximately 6.8 kohm from VREF to GND gives about 1.34 V with 3.3 V SLEEP, approximately 1.2 A using the nominal 1.1 V/A sense scaling. Confirm tolerances and the populated carrier revision. Do not change the CS resistor to implement ADC filtering: it also sets current regulation. [Carrier schematic](https://www.pololu.com/file/0J1862/drv887x-single-brushed-dc-motor-driver-carrier-schematic.pdf).

This ceiling protects the power stage against excessive transients; it does **not** make a stalled motor safe. Aim for sustained motor current below roughly 25% of nominal stall (0.225 A), consistent with the motor manufacturer's general guidance. Establish actual loaded current experimentally. Firmware must stop on excess current, missing encoder motion under command, driver fault or control-loop timeout. Do not deliberately hold the gearbox stalled; do not reverse instantly at speed.

## 3. Battery and power domains

Use a NiMH pack first to keep the nominal motor voltage below 12 V without a motor buck converter. The pack/charger datasheet must establish charging, discharge current and cutoff limits; those documents cannot be supplied until the exact pack is selected. Disconnect the pack from the robot to charge it. A provisional low-battery stop near **8.8 V under load**, with filtering and hysteresis, must be reconciled with that pack's limits; pack voltage alone cannot identify a weak cell.

For planning only, 9.6 V × 2 Ah is 19.2 Wh. At an assumed 6 W battery load and 70% usable energy, runtime is approximately **2.2 hours**. Neither load nor runtime is measured; pack capacity remains a purchasing choice. Allow approximately 0.33 A battery current for a 5 V/0.5 A logic load at 8.8 V and 85% conversion efficiency, so the 2.25 A motor allowance plus logic remains below the proposed 3 A pack requirement.

**Architecture clarification:** section 3 of [architecture.md](architecture.md) currently calls for separate regulated supply paths. This baseline proposes a dedicated **battery-fed motor branch with driver current regulation**, and a separate **5 V regulated logic branch**. The motor bus itself is not fixed-voltage regulated. Record acceptance of this refinement before freezing the wiring; if a fixed motor rail remains mandatory, select and revalidate a motor converter and its regenerative-energy handling rather than reusing the logic buck.

```text
8S NiMH + -- F1 near pack -- master switch --+-- latching motor disconnect --+-- L driver VIN
                                           |                               +-- R driver VIN
                                           |                               +-- local bulk/clamp
                                           +-- logic branch fuse -- 5 V buck --+-- Nucleo E5V
                                           |                                  +-- encoder VCC x2
                                           +-- RG-9 J1 V+ (fused branch)

Nucleo 3V3 ------------------ encoder buffer VCC, VL53L1X VIN, signal pull-ups
Battery - / distribution GND -- separate returns from drivers, buck, Nucleo and sensors
Driver OUT1/OUT2 ------------ only the corresponding motor winding
MCU MOTOR_ARM -- auxiliary disconnect contact -- both SLEEP inputs (local pull-downs)
```

- Motor current must never pass through the Nucleo, USB cable, breadboard rails or signal jumpers. Use short, twisted motor pairs and separate power returns meeting at the distribution point. Encoder ground is signal ground, not either motor terminal.
- Provisional F1 is a **3 A time-delay fuse**, with pack wiring/connectors and switches rated above that current at DC. Final fuse time-current curve must tolerate startup yet protect the weakest wire/contact. Budget a separately fused 1 A logic/sensor branch; it does not replace the Nucleo's input-current limit.
- Use a suitably **DC-rated latching disconnect** to break motor positive independently of software. An auxiliary contact also opens the SLEEP command; driver-side pull-downs disable both bridges. Arrange release/rearming so reconnecting the supply never resumes motion automatically. Fault disable and power removal cause **coasting**, not an instantaneous mechanical stop.
- Start with 470 microfarad/35 V bulk capacitance near each driver, retaining carrier ceramics, plus a 100 nF ceramic across each motor's terminals. Validate on an oscilloscope. Braking, long leads and opening the disconnect can raise the isolated motor bus; select a TVS/clamp with standoff above the pack ceiling and worst-case clamping below driver/capacitor limits. Energy rating and exact part remain open. Bulk capacitance alone is not proof of adequate suppression. See [TI power-supply and bulk-capacitance guidance](https://www.ti.com/lit/ds/symlink/drv8874.pdf).
- Do not connect a motor converter's output to the 5 V rail. A later lithium substitution changes maximum voltage, stall sizing, charger, protection and cutoff requirements and is not an interchangeable purchase.

### Nucleo and USB

For **MB1136**, feed the measured 5 V buck output to **E5V, CN7 pin 6**, and common GND to CN7 pin 8. Set **JP5 pins 2–3 (E5V)**, remove JP1 and retain the normal IDD/JP6 connection. E5V requires 4.75–5.25 V and has a 500 mA input limit; the buck's capacity does not increase that limit. Supply encoders directly from the buck, not through E5V. Budget at most 100 mA of external load on Nucleo 3V3 and confirm regulator headroom on the actual board.

Power E5V first, then attach ST-LINK USB for debugging; disconnect USB before removing external power. For USB-only logic tests, disconnect the external 5 V source and select U5V with JP5 pins 1–2. Keep motor power disconnected. Do not join USB 5 V and buck outputs, or apply battery voltage to E5V/3V3. Confirm revision-specific instructions in [ST UM1724](https://www.st.com/resource/en/user_manual/dm00105823-stm32-nucleo-32-boards-stmicroelectronics.pdf), power-supply section and F446RE connector table.

## 4. Sensor and encoder interfaces

**Encoders:** blue is VCC (use regulated 5 V), green GND, yellow A and white B; red/black are the separate motor winding. Encoder supply range is 3.5–20 V, up to 10 mA each, and outputs swing to VCC. Consequently **3.3 V supply is out of specification and direct 5 V output wiring is excluded**. [Motor wiring specification](https://www.pololu.com/product/4886).

Route all four outputs through separate SN74LVC14A gates powered at 3.3 V; add 100 nF at buffer VCC and tie unused inputs to GND. Inverting both A and B preserves quadrature order. Verify polarity with a hand-turned wheel. Keep cables short and away from PWM wiring; enable modest timer input filtering after checking pulse widths. Use a signed modular delta for timer wraparound.

**Distance:** poll VL53L1X over I²C at 7-bit address **0x29**, initially 100 kHz. Its specified maximum is up to 4 m, with roughly 20 mA typical/40 mA peak consumption; sunlight, target reflectivity and cover contamination reduce useful range. Set an initial 0.30 m obstacle threshold, then measure stopping distance and latency at the speed cap. Invalid/stale measurements must stop motion. This single forward sensor does not protect the rear or detect every low obstacle. Leave XSHUT and GPIO1 unconnected initially; they are not level-shifted like SDA/SCL. [Carrier interface details](https://www.pololu.com/product/3415), [ST sensor datasheet](https://www.pololu.com/file/0J1506/VL53L1X.pdf).

**Rain:** connect RG-9 J1 V+ to the fused battery branch (5–16 V supported), GND to common ground, and OUT to PC4 with a 10 kohm pull-up to **3.3 V**. OUT sinks low during rain; never pull it up to battery voltage. Start with all sensitivity/extension switches OFF for drop sensitivity without extended hold; validate with controlled droplets away from exposed electronics. Leave J2 unconnected. [RG-9 instructions](https://rainsensors.com/wp-content/uploads/sites/3/2020/07/2020.07.16-rg-9_instructions.pdf).

The RG-9 dry indication cannot distinguish a broken wire or lost sensor power. Treat rain sensing as advisory telemetry in this prototype, not proof that exposed electronics are safe outdoors. Lens placement and rain-sensor mounting require a dry mechanical mock-up. A tipping-bucket gauge was not selected because robot tilt and movement complicate rainfall measurement; an exposed resistive rain plate would add corrosion and calibration work.

## 5. Preliminary NUCLEO-F446RE pin map

This is a proposed assignment, checked against the [STM32F446xC/E alternate-function tables](https://www.st.com/resource/en/datasheet/stm32f446re.pdf) and UM1724 F446RE Morpho pin table. Verify it in STM32CubeMX and against the physical board before connecting power. Pin numbers are **header contacts**, not MCU package pins.

| Signal | STM32 pin | Header | Function / wiring |
|---|---|---|---|
| Left encoder A / B | PB4 / PB5 | CN10-27 / CN10-29 | AF2, TIM3_CH1 / CH2, encoder mode, buffered 3.3 V |
| Right encoder A / B | PB6 / PB7 | CN10-17 / CN7-21 | AF2, TIM4_CH1 / CH2, encoder mode, buffered 3.3 V |
| Left / right PWM | PA8 / PA9 | CN10-23 / CN10-21 | AF1, TIM1_CH1 / CH2 to driver EN; start at 20 kHz |
| Left / right direction | PC6 / PC7 | CN10-4 / CN10-19 | GPIO outputs to PH |
| Both drivers MOTOR_ARM | PC8 | CN10-2 | GPIO through disconnect auxiliary contact to SLEEP; default low |
| Left / right nFAULT | PB12 / PB13 | CN10-16 / CN10-30 | GPIO inputs, separate 3.3 V pull-ups; EXTI12 / EXTI13 optional |
| Left / right current | PC0 / PC1 | CN7-38 / CN7-36 | ADC1_IN10 / IN11; see conditioning below |
| Battery voltage | PA0 | CN7-28 | ADC1_IN0; divider below |
| Distance SCL / SDA | PB8 / PB9 | CN10-3 / CN10-5 | AF4, I2C1, open drain; carrier pull-ups referenced to 3.3 V |
| Rain OUT | PC4 | CN10-34 | GPIO/EXTI4, active low, external 3.3 V pull-up |
| Status LD2 | PA5 | Onboard; also CN10-11 | GPIO LED output; reserve this pin |
| Diagnostics TX / RX | PA2 / PA3 | ST-LINK VCP; CN10-35 / CN10-37 | AF7, USART2; reserve normal VCP connections |
| Debug SWDIO / SWCLK | PA13 / PA14 | ST-LINK; CN7-13 / CN7-15 | Reserved for SWD |
| Control tick | No external pin | — | TIM6, 100 Hz initial target; independent of encoder/PWM timers |

Use **Serial Wire** debug, not full JTAG, to free PB4. TIM3 and TIM4 are dedicated to encoder counting and cannot also set independent PWM periods. TIM1 channels share a PWM frequency but have independent duties; initialize compare registers to zero before enabling outputs. Retain the board's normal PC0/PC1 routing and verify solder-bridge settings if modified.

For each CS input, preserve the carrier's 2.49 kohm sense resistor. Add a separate high-impedance 100 kohm/100 kohm divider (approximately 0.55 V/A at ADC), 10 nF at ADC and a long sample time; its parallel loading changes nominal gain slightly, so calibrate. The divider also keeps even a 5.75 V sense excursion below 3.3 V. Account for settling/filter delay in fault detection; do not rely solely on these filtered samples for fast protection.

For battery measurement, use 100 kohm from the switched, fused battery positive to PA0 and 27 kohm from PA0 to GND, with 100 nF across 27 kohm. At 12 V, ADC voltage is approximately **2.55 V**. Use a long ADC sample time, calibrate against a meter, and ensure external power is absent during USB-only operation. Add power-sequencing protection in the final harness so powered analog sources cannot back-power an unpowered MCU. ADC pins must remain within their supply-relative limits even when MCU power is off.

## 6. Open purchases and validation gates

| Open decision | Required evidence before committing |
|---|---|
| Plate supplier, caster, standoffs and fasteners | Scale drawing proving motor-body, battery, Nucleo and sensor clearances; level deck and stable center of mass. Final mass and wheel track. |
| NiMH pack and charger | Manufacturer datasheets: dimensions, capacity, at least 3 A discharge, maximum terminal voltage, allowed cutoff, matching charging method and connector polarity. Runtime target still unconfirmed. |
| Battery-fed motor branch | Resolve the architecture wording noted above before freezing the schematic. A required regulated motor bus would change the converter BOM. |
| Fuses, disconnect, connectors and wire | DC breaking/current ratings and fuse coordination; positive motor isolation plus auxiliary SLEEP contact; manual rearm behavior. |
| TVS/clamp and analog power-off protection | Final circuit/component values, transient-energy calculation and powered/unpowered pin-voltage checks. Required before unrestricted battery motor tests. |
| Buffer package, rain mounting and suppliers | Buildable adapter/harness, genuine exact variants, total cost and local availability. No prices or stock are assumed. |
| Operating envelope | Actual mass, motor load current, surface traction, stopping distance, sunlight range and battery runtime. Grass performance remains unproven. |

Bring up logic alone first: check rails, current consumption, pin voltages and I²C detection. With wheels lifted and a current-limited supply, test one driver, direction, encoder counts and reset-to-disabled behavior, then both motors. Validate disconnect, MCU reset, firmware hang/watchdog, sensor timeout and fault recovery without automatic rearming. Measure driver temperature and motor-bus transients, including disconnect during rotation, before floor tests. None of these physical validations has been performed by this documentation change.
