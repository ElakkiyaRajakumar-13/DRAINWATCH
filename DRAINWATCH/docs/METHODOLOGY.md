# Methodology

1. Start Serial communication at 9600 baud.
2. Configure the two ultrasonic sensors, three LEDs, and buzzer.
3. Set both trigger pins LOW and switch all indicators off.
4. Trigger sensor 1 and measure its ECHO pulse duration.
5. Convert the duration into an approximate distance in centimetres.
6. Wait 60 ms before triggering sensor 2 to reduce possible ultrasonic interference.
7. Validate each reading against the approximate usable range configured in the sketch.
8. Print valid distances or a no-valid-echo message.
9. If either valid sensor reading is at or below the danger threshold, activate the red LED and buzzer.
10. If no danger condition exists but either sensor is invalid, activate the yellow sensor-warning indicator.
11. Otherwise, if either valid distance is at or below the warning threshold, activate the yellow warning indicator.
12. If both readings are valid and above the warning threshold, activate the green normal indicator.
13. Wait 500 ms and repeat.

## Distance calculation

**Distance (cm) = Echo duration (µs) × 0.0343 ÷ 2**

The echo pulse represents the sound's round-trip travel time. Dividing by two gives the one-way distance.

## Threshold configuration

The current sketch uses example danger and warning thresholds of 5 cm and 10 cm. These are demonstration values only and must be calibrated to the physical model. A smaller sensor-to-water distance indicates a higher water level when the sensors are mounted above the water.
