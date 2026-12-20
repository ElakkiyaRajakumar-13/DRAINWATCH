# DRAINWATCH

**Smart Drainage Blockage Detection and Early Warning System**  
*SENSE • CHECK • ALERT*

DRAINWATCH is an Arduino Uno-based educational prototype that uses two HC-SR04 ultrasonic sensors to monitor water-surface distance at two points and provide local LED, buzzer, and Serial Monitor alerts.

## Project gallery

### DRAINWATCH prototype setup

![DRAINWATCH prototype setup](DRAINWATCH/images/prototype-setup.jpg)

### Team working on the project

![Team working on DRAINWATCH](DRAINWATCH/images/project-team-work.jpg)

## Project files

The complete project is organized inside the [DRAINWATCH/](DRAINWATCH/) folder.

- [Project overview and instructions](DRAINWATCH/README.md)
- [Arduino source code](DRAINWATCH/src/DrainWatch.ino)
- [Hardware connections](DRAINWATCH/hardware/CONNECTIONS.md)
- [Project report (PDF)](DRAINWATCH/DrainWatch_Report.pdf)
- [Methodology](DRAINWATCH/docs/METHODOLOGY.md)
- [Testing notes](DRAINWATCH/docs/TESTING.md)
- [Code review](DRAINWATCH/docs/CODE_REVIEW.md)
- [GitHub setup guide](DRAINWATCH/docs/GITHUB_SETUP.md)

## Quick start

1. Install the Arduino IDE.
2. Open DRAINWATCH/src/DrainWatch.ino.
3. Select Arduino Uno and the correct serial port.
4. Verify and upload the sketch.
5. Open the Serial Monitor at 9600 baud.

Read the full project README before assembling or powering the hardware.

## Important note

The source currently defines DANGER_DISTANCE as 0 cm while treating readings greater than zero as valid. Therefore, the danger branch cannot be reached by a valid reading in the original version. See the code review before demonstrating the red LED and buzzer.

## Scope and safety

This is an educational prototype, not a certified drainage safety system. It indicates water-level conditions; it does not directly detect the physical cause of a blockage. The standard HC-SR04 sensor is not waterproof. Keep electronics dry and do not deploy the prototype in a real drain without proper engineering design, protection, and validation.

## Team ELIXORA

**KPR Institute of Engineering and Technology**

1. M Adhithi — 26CS011
2. Kausika M S — 26CS175
3. Jayavarshini M E — 26MI018
4. Elakkiya R — 26IT041
5. Dharshini M — 26IT036
