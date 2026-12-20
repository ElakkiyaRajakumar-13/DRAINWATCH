# DRAINWATCH — Code Review

Review basis: the current Arduino sketch and supplied project report. This document identifies behavior in the existing sketch and suggested improvements; it does not claim that the hardware has been field-tested.

## Overall assessment

The sketch is a straightforward Arduino demonstration. It configures two HC-SR04 sensors, measures echo duration with pulseIn(), calculates distance, prints readings at 9600 baud, and selects LED/buzzer outputs based on the readings.

## Findings

### 1. Critical: danger threshold is unreachable

Current definitions are DANGER_DISTANCE = 0 and WARNING_DISTANCE = 10.

A sensor reading is considered valid only when distance > 0. The danger condition then checks whether a valid distance is <= 0. Those conditions cannot both be true, so the red LED and buzzer cannot activate from a valid measurement in the current sketch.

**Suggested demonstration adjustment:** use a positive danger threshold below the warning threshold, for example 5 cm for danger and 10 cm for warning.

This is only an example starting point. Calibrate both thresholds against the dimensions and safe operating range of the actual prototype. Do not treat 5 cm or 10 cm as universal drainage limits.

### 2. Sensor timeout is handled, but only as a generic invalid reading

The call pulseIn(echoPin, HIGH, 30000) returns zero on timeout, and the function converts that to -1. This is useful basic handling. However, the sketch reports an error only when both sensors are invalid. Consider reporting which individual sensor failed when only one reading is invalid.

### 3. No filtering of readings

Water ripples, angled surfaces, nearby objects, and electrical noise may cause unstable measurements. Consider taking several readings and using a median or average after rejecting invalid values. Add a suitable interval between sensor measurements to reduce cross-talk.

### 4. Thresholds are fixed constants

The two thresholds are compile-time constants. For a demonstration, this is simple and understandable. For a real installation, thresholds would need calibration and validation for the drain geometry, sensor mounting height, and operating conditions.

### 5. Output logic is easy to follow

The sketch resets the indicators before setting a new state. Warning/danger checks use either sensor, while normal status requires both sensors to be valid. This behavior should be retained or explicitly documented if the logic is changed.

### 6. Hardware protection is not implemented in software

The standard HC-SR04 is not waterproof. The sketch does not provide environmental protection, remote alerts, data logging, or a certified fail-safe response. These are hardware/system limitations, not defects that can be solved by changing the threshold alone.

## Recommended test cases

| Sensor 1 | Sensor 2 | Expected result after calibrating a positive danger threshold |
|---:|---:|---|
| 25 cm | 32 cm | Normal / green |
| 8 cm | 28 cm | Warning / yellow |
| 4 cm | 25 cm | Danger / red and buzzer |
| -1 | 28 cm | One sensor invalid; no normal state |
| -1 | -1 | Sensor error; indicators off |

These are proposed bench-test inputs, not recorded experimental results. Confirm actual outputs on the assembled prototype and document the measured results.

## Priority order

1. Calibrate a positive danger threshold and verify red LED/buzzer activation.
2. Test each sensor separately, including timeout behavior.
3. Repeat tests and check whether readings are stable.
4. Add filtering and individual sensor-fault messages if time permits.
5. Only consider field use after suitable waterproofing, electrical protection, engineering review, and validation.

## Review conclusion

The sketch is suitable as a basic learning prototype, but its current zero-centimetre danger threshold prevents the danger alert from activating on a valid reading. Correct and test the threshold before claiming that all three status levels work.
