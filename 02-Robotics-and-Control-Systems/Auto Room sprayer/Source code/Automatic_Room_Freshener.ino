/*
  Automatic Room Freshener
  Controller: Arduino UNO
  Sensor: PIR (HC-SR501)
  Actuator: SG90 servo pressing the original actuator of an aerosol can

  Connections:
    PIR VCC  -> UNO 5V
    PIR GND  -> UNO GND
    PIR OUT  -> UNO D2

    SG90 signal -> UNO D9
    SG90 red    -> regulated external 5V recommended
    SG90 brown/black -> external supply GND
    External supply GND MUST connect to UNO GND.

  Safety:
    Use only an unmodified commercial aerosol can with its original nozzle.
    Keep the can upright, ventilate the room, and keep away from ignition sources.
    Test servo movement with the can removed before installation.
*/

#include <Servo.h>

const byte PIR_PIN = 2;
const byte SERVO_PIN = 9;

const int REST_ANGLE = 20;       // Adjust for your mechanical bracket
const int PRESS_ANGLE = 65;      // Adjust so horn gently presses the actuator
const unsigned long SPRAY_HOLD_MS = 350;
const unsigned long COOLDOWN_MS = 30000UL; // 30 seconds between sprays
const unsigned long PIR_WARMUP_MS = 30000UL;

Servo sprayServo;
unsigned long bootTime = 0;
unsigned long lastSprayTime = 0;
bool hasSprayed = false;

void sprayOnce() {
  Serial.println(F("Motion detected: activating spray"));
  sprayServo.write(PRESS_ANGLE);
  delay(SPRAY_HOLD_MS);
  sprayServo.write(REST_ANGLE);

  lastSprayTime = millis();
  hasSprayed = true;
}

void setup() {
  pinMode(PIR_PIN, INPUT);
  Serial.begin(9600);

  sprayServo.attach(SERVO_PIN);
  sprayServo.write(REST_ANGLE);

  bootTime = millis();
  Serial.println(F("Automatic Room Freshener"));
  Serial.println(F("PIR warming up; please wait..."));
}

void loop() {
  unsigned long now = millis();

  // PIR sensors commonly need time to stabilize after power-up.
  if (now - bootTime < PIR_WARMUP_MS) {
    return;
  }

  bool motionDetected = (digitalRead(PIR_PIN) == HIGH);
  bool cooldownComplete = (!hasSprayed || (now - lastSprayTime >= COOLDOWN_MS));

  if (motionDetected && cooldownComplete) {
    sprayOnce();
  }
}
