/*
  DRAINWATCH
  Smart Drainage Blockage Detection and Early Warning System
  Team: ELIXORA | Controller: Arduino Uno | Sensors: 2 x HC-SR04

  This is an educational water-level monitoring prototype.
  The example thresholds below must be calibrated for the physical model.
  They are not universal drainage safety limits.
*/

// Ultrasonic sensor pins
#define TRIG1 2
#define ECHO1 3
#define TRIG2 4
#define ECHO2 5

// Indicator and buzzer pins
#define RED_LED 8
#define YELLOW_LED 9
#define GREEN_LED 10
#define BUZZER 11

// Example thresholds in centimetres.
// A smaller sensor-to-water distance means a higher water level.
const float DANGER_DISTANCE_CM = 5.0;
const float WARNING_DISTANCE_CM = 10.0;

// HC-SR04 practical measurement range (approximate; check your module).
const float MIN_VALID_DISTANCE_CM = 2.0;
const float MAX_VALID_DISTANCE_CM = 400.0;
const unsigned long ECHO_TIMEOUT_US = 30000UL;

float distance1 = -1.0;
float distance2 = -1.0;

float readDistanceCm(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, ECHO_TIMEOUT_US);

  if (duration == 0)
  {
    return -1.0; // No echo received before timeout
  }

  float distance = (duration * 0.0343) / 2.0;

  if (distance < MIN_VALID_DISTANCE_CM ||
      distance > MAX_VALID_DISTANCE_CM)
  {
    return -1.0; // Outside the approximate usable sensor range
  }

  return distance;
}

bool isValidDistance(float distance)
{
  return distance >= MIN_VALID_DISTANCE_CM &&
         distance <= MAX_VALID_DISTANCE_CM;
}

void resetIndicators()
{
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void printReading(const char *label, float distance)
{
  Serial.print(label);

  if (isValidDistance(distance))
  {
    Serial.print(distance, 1);
    Serial.println(" cm");
  }
  else
  {
    Serial.println("NO VALID ECHO");
  }
}

void setup()
{
  Serial.begin(9600);

  pinMode(TRIG1, OUTPUT);
  pinMode(ECHO1, INPUT);
  pinMode(TRIG2, OUTPUT);
  pinMode(ECHO2, INPUT);

  pinMode(RED_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  digitalWrite(TRIG1, LOW);
  digitalWrite(TRIG2, LOW);
  resetIndicators();

  Serial.println();
  Serial.println("==================================");
  Serial.println("       DRAINWATCH STARTED");
  Serial.println("==================================");
  Serial.println("Serial baud rate: 9600");
  Serial.println("Thresholds: Danger <= 5 cm; Warning <= 10 cm");
  Serial.println("Calibrate thresholds for your model.");
}

void loop()
{
  // Read sensors separately to reduce ultrasonic cross-talk.
  distance1 = readDistanceCm(TRIG1, ECHO1);
  delay(60);
  distance2 = readDistanceCm(TRIG2, ECHO2);

  bool sensor1Valid = isValidDistance(distance1);
  bool sensor2Valid = isValidDistance(distance2);

  resetIndicators();

  Serial.println();
  printReading("Sensor 1: ", distance1);
  printReading("Sensor 2: ", distance2);

  // A valid danger reading has the highest priority.
  if ((sensor1Valid && distance1 <= DANGER_DISTANCE_CM) ||
      (sensor2Valid && distance2 <= DANGER_DISTANCE_CM))
  {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    Serial.println("DANGER: WATER LEVEL ABOVE DANGER THRESHOLD");
  }
  // A failed sensor means monitoring is incomplete.
  else if (!sensor1Valid || !sensor2Valid)
  {
    digitalWrite(YELLOW_LED, HIGH);
    Serial.println("SENSOR WARNING: CHECK SENSOR AND CONNECTIONS");
    Serial.println("Monitoring is degraded; do not assume normal status.");
  }
  // Either sensor can trigger a water-level warning.
  else if (distance1 <= WARNING_DISTANCE_CM ||
           distance2 <= WARNING_DISTANCE_CM)
  {
    digitalWrite(YELLOW_LED, HIGH);
    Serial.println("WARNING: WATER LEVEL NEAR WARNING THRESHOLD");
  }
  else
  {
    digitalWrite(GREEN_LED, HIGH);
    Serial.println("STATUS: NORMAL");
  }

  delay(500);
}
