#include <Servo.h>

Servo flushServo;

// Pin configuration
const int irSensor = 2;
const int servoPin = 9;

// Servo positions
const int REST_POSITION = 0;
const int FLUSH_POSITION = 90;

// Time to wait after the person leaves
const unsigned long FLUSH_DELAY = 5000;

bool personDetected = false;
bool waitingToFlush = false;

unsigned long departureTime = 0;

void setup() {
  Serial.begin(9600);

  pinMode(irSensor, INPUT);

  flushServo.attach(servoPin);
  flushServo.write(REST_POSITION);

  Serial.println("Automatic Toilet Flusher Ready");
}

void loop() {
  // Assumes an active-LOW IR sensor:
  // LOW = person/object detected; HIGH = no detection.
  bool detected = (digitalRead(irSensor) == LOW);

  // Person is present
  if (detected) {
    personDetected = true;
    waitingToFlush = false;
  }
  // Person has left
  else if (personDetected && !waitingToFlush) {
    personDetected = false;
    waitingToFlush = true;
    departureTime = millis();

    Serial.println("Person left. Waiting 5 seconds...");
  }

  // Flush after the delay, if no person is detected again
  if (waitingToFlush &&
      !detected &&
      millis() - departureTime >= FLUSH_DELAY) {

    Serial.println("Flushing toilet!");

    flushServo.write(FLUSH_POSITION);
    delay(1000);

    flushServo.write(REST_POSITION);
    delay(1000);

    waitingToFlush = false;
    Serial.println("Flush completed. Ready for next person.");
  }

  delay(50);
}
