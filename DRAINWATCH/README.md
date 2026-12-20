# DRAINWATCH
### Smart Drainage Blockage Detection and Early Warning System

**Tagline:** SENSE • CHECK • ALERT  
**Team:** ELIXORA  
**Institution:** KPR Institute of Engineering and Technology (Autonomous), Coimbatore

DRAINWATCH is an educational prototype that uses an Arduino Uno and two HC-SR04 ultrasonic sensors to measure the distance from each sensor to the water surface. LEDs, a buzzer, and the Serial Monitor provide local indications when readings approach configured levels.

> **What it detects:** water-level conditions at two points. It does not identify the physical cause of a high water level and must not be described as a proven blockage detector or certified safety system.

## Contents
- [Working principle](#working-principle)
- [Hardware components](#hardware-components)
- [Pin connections](#pin-connections)
- [Status logic](#status-logic)
- [Software setup](#software-setup)
- [Testing](#testing)
- [Limitations and safety](#limitations-and-safety)
- [Repository structure](#repository-structure)
- [Team](#team-elixora)

## Problem statement
Leaves, plastic waste, silt, and other debris can restrict drainage flow. Manual inspection does not continuously show changes in water level. This prototype demonstrates non-contact measurement at two locations and local alerts when the measured distance reaches configured thresholds.

## Objectives
1. Measure water-surface distance at two points.
2. Convert ultrasonic echo duration into approximate distance in centimetres.
3. Compare valid measurements with warning and danger thresholds.
4. Indicate status through LEDs and a buzzer.
5. Display sensor readings and status messages in the Serial Monitor.
6. Warn when either sensor does not provide a valid reading.

## Working principle
1. An HC-SR04 sensor sends an ultrasonic pulse toward the water surface.
2. The sensor's ECHO signal remains HIGH for the sound's round-trip travel time.
3. The Arduino calculates the approximate distance:

   **Distance (cm) = Echo duration (µs) × 0.0343 ÷ 2**

4. The Arduino compares the readings with the configured thresholds.
5. LEDs, the buzzer, and Serial Monitor indicate the current state.

A smaller sensor-to-water distance corresponds to a higher water level, assuming the sensor is mounted above the water surface.

## Hardware components

| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Reads sensors and controls outputs |
| HC-SR04 ultrasonic sensor | 2 | Measures water-surface distance |
| Red LED | 1 | Danger indication |
| Yellow LED | 1 | Warning or sensor-fault indication |
| Green LED | 1 | Normal indication |
| Active buzzer | 1 | Audible danger alert |
| Current-limiting resistors | As required | Protect LEDs |
| Breadboard and jumper wires | As required | Circuit connections |
| USB cable / suitable supply | 1 | Power and programming |

## Pin connections

| Component | Signal | Arduino Uno pin |
|---|---|---:|
| Sensor 1 | TRIG | 2 |
| Sensor 1 | ECHO | 3 |
| Sensor 2 | TRIG | 4 |
| Sensor 2 | ECHO | 5 |
| Red LED | Control | 8 |
| Yellow LED | Control | 9 |
| Green LED | Control | 10 |
| Buzzer | Control | 11 |

Connect both sensor VCC pins to 5V and both GND pins to GND. All components must share a common ground. Connect each LED through its own current-limiting resistor and observe LED polarity. Check the buzzer's current requirement; use a suitable transistor driver if the buzzer draws more current than an Arduino pin can safely supply.

See [hardware/CONNECTIONS.md](hardware/CONNECTIONS.md) for the wiring checklist.

## Status logic

The current sketch uses example values of **5 cm for danger** and **10 cm for warning**. Either sensor can trigger a water-level alert.

| Condition | Indication |
|---|---|
| Either valid reading is at or below 5 cm | Red LED + buzzer |
| No danger reading, but either sensor is invalid | Yellow LED + sensor warning |
| Both readings valid; either is above 5 cm and at or below 10 cm | Yellow LED |
| Both readings valid and greater than 10 cm | Green LED |

**Threshold calibration:** 5 cm and 10 cm are demonstration starting values, not universal or field-validated limits. Set them according to the sensor mounting height and dimensions of the physical model. Re-test all states after changing them.

## Software setup
- Arduino IDE
- Board: Arduino Uno (or the exact compatible board used)
- Serial Monitor: **9600 baud**
- Source: [src/DrainWatch.ino](src/DrainWatch.ino)

### Upload steps
1. Install and open the Arduino IDE.
2. Connect the Arduino Uno using USB.
3. Open `src/DrainWatch.ino`.
4. Select **Tools → Board → Arduino Uno**.
5. Select the correct port under **Tools → Port**.
6. Click **Verify** to compile.
7. Click **Upload**.
8. Open **Tools → Serial Monitor** and select **9600 baud**.
9. Check the displayed readings and status messages.

## Testing
The values below are proposed test scenarios, not recorded experimental results.

| Sensor 1 | Sensor 2 | Expected indication |
|---:|---:|---|
| 25 cm | 32 cm | Green / normal |
| 8 cm | 28 cm | Yellow / warning |
| 24 cm | 9 cm | Yellow / warning |
| 4 cm | 25 cm | Red + buzzer / danger |
| Invalid | 25 cm | Yellow / sensor warning |
| Invalid | Invalid | Yellow / sensor warning |

Record actual measured readings and observations during practical testing. Do not report proposed values as completed experiments. See [docs/TESTING.md](docs/TESTING.md).

## Limitations and safety
- This is an educational prototype, not a certified or field-validated safety device.
- The system indicates water level; it does not prove that a blockage is present or identify its cause.
- Standard HC-SR04 modules are not waterproof.
- Ripples, foam, angled surfaces, temperature, nearby objects, and mounting position can affect readings.
- The example thresholds require calibration for the demonstration setup.
- Alerts are local; the current project does not provide wireless notifications or cloud data logging.
- The sketch has not been verified here on your physical circuit. Compile and test it with the actual hardware before demonstration.

**Safety:** Keep the Arduino, breadboard, and wiring dry. Do not place unprotected electronics inside a drain or near flowing water. Use suitable enclosures and engineering validation before considering any real-world deployment.

## Repository structure
```text
DRAINWATCH/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   └── DrainWatch.ino
├── hardware/
│   └── CONNECTIONS.md
├── docs/
│   ├── CODE_REVIEW.md
│   ├── FUTURE_SCOPE.md
│   ├── GITHUB_SETUP.md
│   ├── METHODOLOGY.md
│   └── TESTING.md
├── images/
│   ├── project-team-work.jpg
│   └── prototype-setup.jpg
└── DrainWatch_Report.pdf
```

## Team ELIXORA
The existing project documentation lists:
- M Adhithi — 26CS011
- Kausika M S — 26CS175
- Jayavarshini M E — 26MI018
- Elakkiya R — 26IT041
- Dharshini M — 26IT036

**Before submission:** verify every member's spelling and register number against the official college records and the report. The repository documentation must match the approved team list.

## Project photographs
### Team working on the prototype
![Team working on DRAINWATCH](images/project-team-work.jpg)

### Prototype setup
![DRAINWATCH prototype setup](images/prototype-setup.jpg)

## Project report
The project report is included as [DrainWatch_Report.pdf](DrainWatch_Report.pdf).

## License
See [LICENSE](LICENSE).
