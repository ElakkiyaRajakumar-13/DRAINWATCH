# DRAINWATCH
### Smart Drainage Blockage Detection and Early Warning System
**Tagline:** SENSE • CHECK • ALERT  
**Team:** ELIXORA  
**Institution:** KPR Institute of Engineering and Technology (Autonomous), Coimbatore

DRAINWATCH is a low-cost educational prototype that monitors water-surface distance at two points using two HC-SR04 ultrasonic sensors connected to an Arduino Uno. It uses LEDs, a buzzer and the Arduino Serial Monitor to indicate programmed water-level conditions.

> **Scope note:** DRAINWATCH indicates an unusual water-level condition. It does not directly identify the physical cause of a blockage, replace manual inspection, or function as a certified safety device.

## Problem statement
Leaves, plastic waste, silt and other debris can restrict drainage flow. Periodic manual inspection may not provide continuous information about changing water levels. DRAINWATCH demonstrates repeated, non-contact measurement at two locations and local alerts when readings approach configured limits.

## Objectives
- Measure the distance from two ultrasonic sensors to the water surface.
- Convert echo duration into approximate distance in centimetres.
- Compare valid readings with warning and danger limits.
- Show normal, warning and danger states using LEDs and a buzzer.
- Display readings and status messages in the Serial Monitor.
- Identify when both sensors return invalid readings.

## How it works
1. Each HC-SR04 emits an ultrasonic pulse toward the water surface.
2. The Arduino measures the returning ECHO pulse duration.
3. Distance is calculated using:

   `Distance (cm) = Echo duration (µs) × 0.0343 ÷ 2`

4. The controller compares the two readings with the programmed thresholds.
5. LEDs, buzzer and Serial Monitor communicate the resulting status.

A smaller sensor-to-water distance indicates a higher water level.

## Hardware components
| Component | Quantity | Purpose |
|---|---:|---|
| Arduino Uno | 1 | Reads sensors and controls outputs |
| HC-SR04 ultrasonic sensor | 2 | Measures water-surface distance at two points |
| Red LED | 1 | Programmed danger indication |
| Yellow LED | 1 | Warning indication |
| Green LED | 1 | Normal indication |
| Active buzzer | 1 | Audible danger alert |
| Current-limiting resistors | As required | Protect LEDs |
| Breadboard and jumper wires | As required | Temporary circuit connections |
| USB cable / regulated supply | 1 | Power and programming |

## Pin connections
The following assignments are taken from the project report and the supplied Arduino program.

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

Both sensors use the Arduino 5V and GND. Connect all grounds together. Connect each LED through its own current-limiting resistor (the report suggests 220–330 Ω for a basic demonstration). Check the buzzer's current requirement; use a suitable transistor driver if it exceeds the safe output-pin current.

**Hardware safety:** Keep water away from the Arduino and breadboard. The standard HC-SR04 is not waterproof. Confirm the board, pinout, polarity and wiring before powering the circuit.

## Status logic
| Condition | Expected indication |
|---|---|
| Both valid readings are greater than 10 cm | Green LED |
| Either valid reading is greater than 0 cm and at or below 10 cm | Yellow LED |
| Either valid reading is at or below the danger threshold | Red LED + buzzer |
| Both readings are invalid | All indicators off; sensor-error message |

The program checks both sensors using an OR condition for warning/danger: either sensor can trigger the corresponding state. Normal status requires both readings to be valid.

## Important threshold note
The supplied report's program uses `DANGER_DISTANCE = 0` cm and `WARNING_DISTANCE = 10` cm. Since the code treats only distances greater than zero as valid, a valid reading cannot satisfy the 0 cm danger threshold. Consequently, the red LED and buzzer cannot be activated by a valid reading in this exact version.

For a three-state demonstration, the report recommends trying a positive danger threshold such as 5 cm while retaining the 10 cm warning threshold. This is a suggested test setting, **not** the exact threshold in the supplied report. Calibrate thresholds to the dimensions of your demonstration setup and test safely.

## Software
- Arduino IDE
- Arduino language (based on C/C++)
- Serial Monitor at **9600 baud**

The source file is `src/DrainWatch.ino`.

## Upload and run
1. Install and open the Arduino IDE.
2. Connect the Arduino Uno to your computer using USB.
3. Open `src/DrainWatch.ino`.
4. Select **Tools → Board → Arduino Uno** (or the exact compatible board).
5. Select the correct port under **Tools → Port**.
6. Verify/compile the sketch.
7. Upload it to the board.
8. Open **Tools → Serial Monitor**.
9. Set the baud rate to **9600**.
10. Observe the two sensor readings and status messages.

## Testing
The report's example scenarios are illustrative expected outputs, not measurements from a field installation.

| Sensor 1 | Sensor 2 | Expected result in supplied code |
|---:|---:|---|
| 25 cm | 32 cm | Green LED; normal |
| 8 cm | 28 cm | Yellow LED; warning |
| 24 cm | 9 cm | Yellow LED; warning |
| 7 cm | 6 cm | Yellow LED; warning |
| -1 | 18 cm | All indicators off; no normal status |
| -1 | 8 cm | Yellow LED; warning |
| -1 | -1 | All indicators off; sensor error |

Record actual readings during your own practical testing; do not present illustrative values as experimental results.

## Limitations
- Educational prototype; not field validated or a certified safety device.
- Indicates water level, not the actual cause of a blockage.
- Standard HC-SR04 sensors and breadboard wiring are not protected against water, dust or debris.
- Measurements may be affected by temperature, ripples, foam, obstacles and moisture.
- No averaging/filtering in the supplied program.
- No dedicated message for a single failed sensor.
- Alerts are local; no wireless notification or data logging.

## Future scope
- Average or median filtering and plausibility checks.
- Dedicated notification for a single sensor failure.
- Waterproof sensing hardware and protected enclosure.
- Threshold calibration for the actual drain/channel.
- Wireless notifications and data logging.
- Longer-duration and field testing under appropriate supervision.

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
│   ├── METHODOLOGY.md
│   ├── TESTING.md
│   └── FUTURE_SCOPE.md
├── images/
│   └── (add your own project photographs here)
└── DrainWatch_Report.pdf
```

## Team ELIXORA
- M Adhithi — 26CS011
- Kausika M S — 26CS175
- Jayavarshini M E — 26MI018 (verify/correct the roll number if needed)
- Elakkiya R — 26IT041
- Dharshini — 26IT036 (verify/correct the roll number if needed)

## Project photographs

### Team working on the prototype
![Team working on DRAINWATCH](images/project-team-work.jpg)

### DRAINWATCH prototype and project display
![DRAINWATCH prototype setup](images/prototype-setup.jpg)

## Project report
The original 38-page project report is included as `DrainWatch_Report.pdf`.

## Disclaimer
This repository documents an educational prototype. It should not be deployed as a real drainage safety or warning system without engineering review, suitable environmental protection, validation, and approval by responsible authorities.
