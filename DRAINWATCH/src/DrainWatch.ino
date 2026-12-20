/*
  DRAINWATCH - Smart Drainage Blockage Detection and Early Warning System
  Team: ELIXORA
  Controller: Arduino Uno
  Sensors: 2 x HC-SR04

  IMPORTANT:
  This is the program as documented in the project report.
  The report uses DANGER_DISTANCE = 0 cm. Since valid readings must be > 0,
  the danger branch cannot be reached by a valid reading. For a three-state
  demonstration, change it to a suitable positive value (for example 5 cm),
  after testing and calibrating for your model.
*/

// Ultrasonic Sensor 1
#define TRIG1 2
#define ECHO1 3

// Ultrasonic Sensor 2
#define TRIG2 4
#define ECHO2 5

// LEDs
#define RED_LED 8
#define YELLOW_LED 9
#define GREEN_LED 10

// Buzzer
#define BUZZER 11

// Distance thresholds (cm)
#define DANGER_DISTANCE 0
#define WARNING_DISTANCE 10

float distance1, distance2;

// Measure distance using an HC-SR04 sensor.
// Returns -1 when no echo is received before timeout.
float getDistance(int trigPin, int echoPin)
{
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0)
  {
    return -1;
  }

  return duration * 0.0343 / 2;
}

// Turn off all indicators before selecting the current status.
void resetIndicators()
{
  digitalWrite(RED_LED, LOW);
  digitalWrite(YELLOW_LED, LOW);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(BUZZER, LOW);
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

  resetIndicators();

  Serial.println("DRAINWATCH SYSTEM STARTED");
}

void loop()
{
  // Read both sensors
  distance1 = getDistance(TRIG1, ECHO1);
  delay(60);
  distance2 = getDistance(TRIG2, ECHO2);

  // Display readings
  Serial.print("Sensor 1: ");
  Serial.print(distance1);
  Serial.print(" cm | Sensor 2: ");
  Serial.print(distance2);
  Serial.println(" cm");

  resetIndicators();

  // Check sensor readings
  bool sensor1Valid = distance1 > 0;
  bool sensor2Valid = distance2 > 0;

  // Both sensors failed
  if (!sensor1Valid && !sensor2Valid)
  {
    Serial.println("SENSOR ERROR - CHECK CONNECTIONS");
  }

  // Danger condition
  else if ((sensor1Valid && distance1 <= DANGER_DISTANCE) ||
           (sensor2Valid && distance2 <= DANGER_DISTANCE))
  {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
    Serial.println("DANGER! POSSIBLE DRAIN BLOCKAGE");
  }

  // Warning condition
  else if ((sensor1Valid && distance1 <= WARNING_DISTANCE) ||
           (sensor2Valid && distance2 <= WARNING_DISTANCE))
  {
    digitalWrite(YELLOW_LED, HIGH);
    Serial.println("WARNING! WATER LEVEL RISING");
  }

  // Normal condition
  else if (sensor1Valid && sensor2Valid)
  {
    digitalWrite(GREEN_LED, HIGH);
    Serial.println("DRAIN STATUS: NORMAL");
  }

  delay(500);
}
