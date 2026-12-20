# Hardware connections

Pin assignments are copied from the DRAINWATCH project report.

| Device | Signal | Arduino Uno pin |
|---|---|---:|
| HC-SR04 sensor 1 | TRIG | 2 |
| HC-SR04 sensor 1 | ECHO | 3 |
| HC-SR04 sensor 2 | TRIG | 4 |
| HC-SR04 sensor 2 | ECHO | 5 |
| Red LED | Control | 8 |
| Yellow LED | Control | 9 |
| Green LED | Control | 10 |
| Buzzer | Control | 11 |

## Wiring checklist
- Sensor VCC to 5V; sensor GND to GND.
- Connect all component grounds to a common GND.
- Each LED needs its own series current-limiting resistor.
- Check LED polarity.
- Check buzzer current; use a transistor driver if needed.
- Keep the electronics away from water. Standard HC-SR04 modules are not waterproof.
- Confirm the pinout and wiring before powering the board.
- Open Serial Monitor at 9600 baud.
