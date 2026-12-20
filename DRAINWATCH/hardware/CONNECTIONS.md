# Hardware Connections

The pin assignments below match the Arduino sketch in this repository.

| Component | Signal | Arduino Uno pin |
|---|---|---:|
| HC-SR04 sensor 1 | TRIG | 2 |
| HC-SR04 sensor 1 | ECHO | 3 |
| HC-SR04 sensor 2 | TRIG | 4 |
| HC-SR04 sensor 2 | ECHO | 5 |
| Red LED | Control | 8 |
| Yellow LED | Control | 9 |
| Green LED | Control | 10 |
| Active buzzer | Control | 11 |

## Power and wiring checklist

- Connect both HC-SR04 VCC pins to the board's 5V supply.
- Connect both HC-SR04 GND pins to GND.
- Connect all component grounds to a common ground.
- Connect each LED through its own current-limiting resistor. Confirm LED polarity.
- Confirm the buzzer type and current requirement. Use a transistor driver and suitable supply if required; do not exceed the Arduino pin's current rating.
- Keep the electronics and breadboard dry.
- Check all connections before applying power.

## Sensor mounting

Mount both sensors securely, facing the water surface as vertically as practical. Avoid obstructions and keep the sensor faces dry. The standard HC-SR04 is not waterproof and is not intended for direct exposure to water or harsh drainage environments.

## Notes

The pin list is a wiring reference, not a substitute for checking the actual module labels and board connections. Thresholds must be calibrated after the sensors are mounted.
