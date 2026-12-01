# Theory and Calculations

This note follows the supplied `pbl_working.docx` and the corrected Arduino sketch. The sketch's sample count has been set to 15 to match the document, and the wiper has been set to 0° and 120° for six complete cycles as requested.

## Working principle

At startup, the Arduino records an LDR reference and solar-panel voltage reference when the LDR reading reaches the configured minimum. During operation, it checks whether the LDR reading is at least 75% of the startup reference. If light is insufficient, monitoring pauses.

When light is sufficient, the controller compares the current estimated panel voltage with 75% of the startup reference voltage. If the voltage is at or below that threshold, the relay activates the **mist maker** for four seconds. The servo then moves the wiper between 0° and 120° for six complete cycles. After a 10-second settling period, the system measures again. A maximum of two cleaning rounds are attempted per cleaning event.

## 1. Average sensor readings

The sketch takes 15 readings per sensor and averages them:

`Average ADC reading = (sum of samples) / 15`

## 2. Solar-panel voltage estimate

The Arduino ADC reading ranges from 0 to 1023. With the code's assumed 5.0 V reference:

`Voltage at A1 = (average ADC reading × 5.0) / 1023`

With the assumed divider multiplier of 2:

`Estimated panel voltage = voltage at A1 × 2`

The multiplier is valid only if the actual voltage divider has the assumed ratio. The A1 voltage must stay within the board's permitted input range.

## 3. Light sufficiency threshold

`Minimum monitoring LDR reading = startup LDR reference × 0.75`

If the measured LDR reading is below this value, the sketch waits. This assumes the particular LDR circuit's reading increases with light; verify this with your actual module.

## 4. Solar-panel cleaning threshold

`Cleaning threshold = startup solar-voltage reference × (1 − 0.25)`

Therefore:

`Cleaning threshold = startup solar-voltage reference × 0.75`

A reading at or below the threshold triggers misting and wiping, provided the LDR indicates sufficient light.

## Calibration note

Startup reference values depend on conditions at the time of calibration. Start with a reasonably clean panel in stable, bright light. The references are held in RAM and are recalibrated after restart. A low voltage can also be caused by shade, changing irradiance, temperature, electrical loading, or wiring; it does not conclusively prove dust.
