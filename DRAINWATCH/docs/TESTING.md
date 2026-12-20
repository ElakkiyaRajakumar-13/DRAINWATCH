# Testing plan

The original report labels its scenarios as illustrative expected outputs; it does not claim that these are measured field results.

| Scenario | Sensor 1 | Sensor 2 | Expected result |
|---|---:|---:|---|
| Normal | 25 cm | 32 cm | Green LED |
| Warning at sensor 1 | 8 cm | 28 cm | Yellow LED |
| Warning at sensor 2 | 24 cm | 9 cm | Yellow LED |
| Both warning | 7 cm | 6 cm | Yellow LED |
| Sensor 1 invalid | -1 | 18 cm | All indicators off; no normal status |
| Sensor 1 invalid, sensor 2 warning | -1 | 8 cm | Yellow LED |
| Both invalid | -1 | -1 | All indicators off; sensor error |

## Practical test record
Record actual values and observations during your own supervised, controlled test. Compare the displayed distances with a ruler or tape measurement. Do not place the unprotected electronics near water.

## Threshold issue
The supplied danger threshold is 0 cm, but valid readings are defined as greater than zero. A positive test threshold such as 5 cm is suggested in the report for demonstrating a danger state, with warning at 10 cm. Treat this as a configurable test recommendation, not a measured result.
