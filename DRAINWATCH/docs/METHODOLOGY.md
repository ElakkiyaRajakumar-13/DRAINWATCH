# Methodology

1. Initialize Serial communication at 9600 baud.
2. Configure both sensor trigger pins, echo pins, LEDs and buzzer.
3. Switch all indicators off.
4. Read sensor 1.
5. Wait 60 milliseconds and read sensor 2.
6. Print both readings to the Serial Monitor.
7. Treat readings greater than zero as valid.
8. If both are invalid, print a sensor-error message.
9. Otherwise check danger, then warning, then normal status.
10. Wait 500 milliseconds and repeat.

Distance formula:

`Distance (cm) = Echo duration (µs) × 0.0343 ÷ 2`

The echo duration represents the sound's round trip, so the calculation divides by two.
