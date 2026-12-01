# Automatic Solar Panel Dust Detection and Cleaning System

**Group 9 · Section I · Arduino-based engineering prototype**

This prototype monitors ambient light and solar-panel voltage. When the panel voltage drops by the configured amount while light is sufficient, the system activates a **mist maker through a relay** and then moves a servo-driven wiper across the panel. **This project uses a mist maker, not a water pump.**

> **Prototype limitation:** A voltage drop does not prove dust is present. Irradiance, shading, panel temperature, panel loading, wiring, and sensor variation can also change voltage. This is a demonstration of threshold-based detection, not a validated dust sensor.

## Features

- Arduino Nano / compatible Arduino controller
- LDR light-condition check
- Solar-panel voltage measurement through a resistor divider
- Relay-switched mist maker, activated for 4 seconds
- Servo wiper movement between 0° and 120° for 6 complete cycles
- 16×2 I2C LCD showing LDR reading, estimated panel voltage, and status
- LED indicator during a cleaning cycle
- Post-cleaning settling period and up to two cleaning rounds per attempt

## How it works

1. At startup, the controller waits for a minimum LDR reading and records the LDR and solar-voltage reference values. Start with the panel reasonably clean and in stable, bright conditions.
2. It samples each analogue input 15 times and averages the readings.
3. Monitoring is paused if the LDR reading falls below 75% of its startup reference.
4. When sufficient light is available, the measured panel voltage is compared with 75% of the startup reference voltage. A drop of 25% or more triggers cleaning.
5. The relay powers the mist maker for 4 seconds to mist the panel surface.
6. The servo moves between 0° and 120° for 6 complete wiping cycles.
7. The controller waits 10 seconds, reads the sensors again, and stops the current cleaning attempt if the voltage rises above the threshold. Otherwise, it may perform a second round.
8. The LCD shows readings and the current status. The system then resumes monitoring.

## Hardware

- Arduino Nano (or compatible board using the same pin assignments)
- Small solar panel used as the monitored source
- LDR sensor or LDR module
- Two equal 10 kΩ resistors for the assumed solar voltage divider (verify panel voltage and divider ratings)
- Relay module suitable for the mist maker's voltage and current
- Mist maker and its correctly rated power supply
- Servo motor and wiper mechanism
- 16×2 LCD with I2C backpack (code address: `0x27`)
- Indicator LED with a suitable series resistor, if using a separate LED
- Breadboard, jumper wires, and suitable regulated power supplies

The actual mist-maker type and electrical ratings were not identifiable from the supplied photos. Confirm them from the component label/datasheet before powering the circuit.

## Pin mapping

| Component / signal | Arduino pin | Notes |
|---|---|---|
| LDR analogue output | A0 | Confirm whether your LDR module's reading rises or falls with light |
| Solar divider output | A1 | Must remain within the board's allowed analogue-input voltage |
| Relay module input | D7 | Code assumes an active-LOW relay; verify before connecting the mist maker |
| Servo signal | D9 | Servo may need a separate suitable supply; share ground where required |
| Indicator LED | D6 | Use a series resistor for a bare LED |
| I2C LCD SDA | A4 on classic Nano/Uno | I2C pins differ on some other boards |
| I2C LCD SCL | A5 on classic Nano/Uno | LCD address is set to `0x27` |
| Logic supply / ground | 5V / GND as appropriate | Follow each module's rated supply voltage |

### Solar voltage divider

The code assumes two equal 10 kΩ resistors and uses a divider multiplier of `2.0`:

`Estimated panel voltage = (ADC reading × 5.0 / 1023) × 2.0`

This calculation is only correct for the stated divider and a 5 V ADC reference. Measure and verify the real divider ratio. Never connect a panel directly to A1 if its voltage can exceed the board's allowed input range. Account for maximum open-circuit voltage in bright sunlight.

## Power and safety

- **Do not power the mist maker or servo directly from an Arduino I/O pin.** Use correctly rated external supplies and switching hardware.
- Confirm the relay contact ratings and the mist maker's voltage/current requirements. The code assumes an active-LOW relay module; test its logic with the mist maker's power disconnected first.
- Keep mist and liquid away from the Arduino, breadboard, USB connection, relay contacts, and other exposed electronics. Use suitable physical separation and splash protection.
- Do not allow the servo to force the wiper against mechanical stops. Test the 0°–120° range with the wiper linkage disconnected or unloaded, then adjust angles if needed.
- Verify polarity, common-ground requirements, and module supply voltages before powering the complete system.

## Software setup

1. Install the Arduino IDE.
2. Install/select the correct Arduino board package and board (for example, Arduino Nano).
3. Install the `LiquidCrystal_I2C` library through Library Manager. `Servo` and `Wire` are generally provided by the Arduino AVR core.
4. Open `solar_panel_cleaner.ino`.
5. Check the LCD I2C address (`0x27`), relay polarity, voltage-divider ratio, and servo angles.
6. Select the correct board and serial port, then click **Verify** before uploading.
7. Upload the sketch and start the prototype in stable, bright conditions with the panel reasonably clean.

## Configuration reference

| Setting | Value in this repository |
|---|---:|
| Samples averaged per sensor | 15 |
| Minimum LDR reading at startup | 20 |
| Minimum light fraction | 75% of startup LDR reference |
| Voltage drop that triggers cleaning | 25% of startup voltage reference |
| Mist-maker relay on-time | 4 seconds |
| Pause at each servo position | 500 ms |
| Servo positions | 0° and 120° |
| Complete wiping cycles per round | 6 |
| Settling time | 10 seconds |
| Monitoring interval | 3 seconds |
| Maximum rounds per cleaning attempt | 2 |
| Voltage divider multiplier | 2.0 |
| ADC reference used in calculation | 5.0 V |

## Project media

### User-provided prototype photographs

![Electronics and wiper prototype](media/user-prototype-electronics.webp)

![Assembled prototype](media/user-assembled-prototype.webp)

### Additional prototype photos

![Prototype overview](media/prototype-overview.jpg)

![Electronics and wiper arrangement](media/electronics-and-wiper.jpg)

### Demonstration videos

- [Prototype demonstration 1](media/prototype-demonstration-1.mp4)
- [Prototype demonstration 2](media/prototype-demonstration-2.mp4)

## Documentation

- [`docs/pbl_working-original.docx`](docs/pbl_working-original.docx) — supplied project working-principle and calculations document.
- [`docs/THEORY_AND_CALCULATIONS.md`](docs/THEORY_AND_CALCULATIONS.md) — readable summary of the operating principle and equations.
- [`docs/GITHUB_UPLOAD_GUIDE.md`](docs/GITHUB_UPLOAD_GUIDE.md) — steps to create a public repository and upload these files.

## Known limitations and future improvements

- Voltage reduction is an indirect signal and cannot uniquely identify dust.
- A startup reference can be misleading if startup conditions are cloudy, shaded, or the panel is already dirty.
- The LDR is a basic light-condition check, not a calibrated irradiance sensor.
- The project does not measure panel current or calculate actual power.
- There is no mist reservoir-level feedback or empty-reservoir detection.
- Startup calibration waits until the minimum LDR reading is reached.
- The sketch uses blocking delays; a non-blocking state machine could improve responsiveness.

Possible improvements include measuring voltage and current together, validating readings under matched light conditions, adding reservoir-level detection, adding a manual stop/override, and implementing fault handling.

## Repository structure

```text
automatic-solar-panel-dust-detection-cleaning-system/
├── README.md
├── solar_panel_cleaner.ino
├── LICENSE
├── .gitignore
├── media/
└── docs/
    ├── pbl_working-original.docx
    ├── THEORY_AND_CALCULATIONS.md
    └── GITHUB_UPLOAD_GUIDE.md
```

## License

This repository includes an MIT License. Retain the copyright line or replace the placeholder with the project team's chosen attribution before publishing.
