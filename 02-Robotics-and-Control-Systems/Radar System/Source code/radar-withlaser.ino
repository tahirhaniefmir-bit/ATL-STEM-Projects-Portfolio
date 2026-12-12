#include <Servo.h>

// ================= PIN DEFINITIONS =================
#define TRIG_PIN     8
#define ECHO_PIN     9
#define SERVO_PIN    11
#define BUZZER_PIN   10
#define LASER_PIN    7       // BC557 BASE

// ================= SETTINGS =================
#define DETECTION_DISTANCE 20   // cm
#define SERVO_MIN_ANGLE 0
#define SERVO_MAX_ANGLE 180

Servo radarServo;

long duration;
int distance;

// ==================================================
// SETUP
// ==================================================
void setup() {

  Serial.begin(9600);

  // HC-SR04
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  // Buzzer
  pinMode(BUZZER_PIN, OUTPUT);

  // BC557 base
  pinMode(LASER_PIN, OUTPUT);

  // Servo
  radarServo.attach(SERVO_PIN);

  // Initial conditions
  radarServo.write(0);

  digitalWrite(BUZZER_PIN, LOW);

  // BC557 PNP:
  // HIGH = OFF
  digitalWrite(LASER_PIN, HIGH);

  delay(1000);

  Serial.println("RADAR SYSTEM STARTED");
  Serial.println("Angle,Distance");
}

// ==================================================
// MAIN LOOP
// ==================================================
void loop() {

  // ------------------------------------------
  // SWEEP 0 TO 180 DEGREES
  // ------------------------------------------
  for (int angle = SERVO_MIN_ANGLE;
       angle <= SERVO_MAX_ANGLE;
       angle++) {

    radarServo.write(angle);

    delay(30);

    distance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    checkObject(distance);
  }


  // ------------------------------------------
  // SWEEP 180 TO 0 DEGREES
  // ------------------------------------------
  for (int angle = SERVO_MAX_ANGLE;
       angle >= SERVO_MIN_ANGLE;
       angle--) {

    radarServo.write(angle);

    delay(30);

    distance = getDistance();

    Serial.print(angle);
    Serial.print(",");
    Serial.println(distance);

    checkObject(distance);
  }
}

// ==================================================
// OBJECT DETECTION
// ==================================================
void checkObject(int d) {

  if (d > 0 && d <= DETECTION_DISTANCE) {

    // Object detected
    digitalWrite(BUZZER_PIN, HIGH);

    // BC557 is PNP
    // LOW = transistor ON = LASER ON
    digitalWrite(LASER_PIN, LOW);

  }
  else {

    // No object
    digitalWrite(BUZZER_PIN, LOW);

    // BC557 OFF
    digitalWrite(LASER_PIN, HIGH);
  }
}

// ==================================================
// HC-SR04 DISTANCE MEASUREMENT
// ==================================================
int getDistance() {

  // Make sure trigger starts LOW
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  // Send 10 us trigger pulse
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Read echo
  duration = pulseIn(ECHO_PIN, HIGH, 30000);

  // No echo
  if (duration == 0) {
    return 400;
  }

  // Calculate distance
  int d = duration * 0.0343 / 2;

  return d;
}