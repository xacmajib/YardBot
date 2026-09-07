# ADC, DAC, and Other Analog Peripherals

## What they do

An analog signal varies over a range of voltages. An analog-to-digital converter (ADC) represents an input voltage as a number. A digital-to-analog converter (DAC) turns a number into an output voltage. A GPIO input instead classifies a voltage as a digital high or low.

The STM32F446 family provides 12-bit ADC and DAC peripherals; available external channels depend on the package and pin routing. See the [ST product description](https://www.st.com/en/microcontrollers-microprocessors/stm32f446re.html).

## ADC resolution and reference

An N-bit ADC has `2^N` possible codes. For 12 bits, these are 0 through 4095. With an ideal 3.3 V reference span:

```text
nominal step = 3.3 V / 4096 = about 0.806 mV
voltage estimate = code * 3.3 V / 4095
```

The estimate maps the endpoints conveniently; exact transfer behavior includes quantization and device errors. More bits do not guarantee equally good accuracy. Reference error, noise, offset, input settling, and board layout all matter.

An ADC samples at discrete times. Signals varying too quickly can appear as false lower-frequency signals (aliasing). Choose a sampling rate and analog filtering appropriate to the signal; filtering after conversion cannot undo aliasing already introduced.

## Connecting a signal

The ADC input must stay within its specified analog input range. Digital 5 V tolerance, where available, does not imply a pin accepts 5 V in analog mode.

An ADC samples onto an internal capacitor. A high-impedance source may need a longer sampling time or a buffer to settle accurately. Conversion time and acquisition time are related but different: a fast conversion does not compensate for an unsettled input.

For a battery divider:

```text
Vadc = Vbattery * Rbottom / (Rtop + Rbottom)
```

Size the divider for maximum battery voltage, including charging and transients, and check source impedance and component tolerances. The actual battery is not yet selected for YardBot, so a final divider cannot be specified here.

## DAC and related functions

A DAC can generate a test voltage or a waveform. It has output range, settling-time, and load limits; it cannot directly drive a motor. PWM is a digital waveform, though a suitable low-pass filter can produce an approximate analog level from it.

Some MCUs also contain comparators that report whether one voltage exceeds another. Do not assume a peripheral from another STM32 family exists on this chip. An ADC analog watchdog is a different function: it checks conversion values against thresholds rather than continuously comparing two external voltages.

## YardBot example

An analog rain sensor could be sampled periodically, filtered, and classified using separate wet and dry thresholds. This hysteresis avoids rapid state changes near one threshold. Preserve timestamps and validity flags; a disconnected input can float to a plausible value.

## Exercise

Using a verified ADC-capable pin, sample a potentiometer connected between the board's permitted analog supply/reference range and ground. Compare readings near the low, middle, and high positions with a multimeter. Check pin conflicts first.

Expected result: codes follow voltage, with a measured amount of variation rather than assumed perfect accuracy.

## Check your understanding

- How do resolution and accuracy differ?
- Why can increasing sampling time improve a reading?
- Why does a battery require input scaling?
- Why is PWM not the same electrical output as a DAC?

## Further reading

Use the ADC and DAC chapters and electrical characteristics linked from the [documentation index](README.md#how-to-use-the-hardware-documentation). See [timers](timers.md) for periodic triggers and [buses](buses.md) for DMA acquisition.
