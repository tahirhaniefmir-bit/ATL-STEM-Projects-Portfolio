/*
  Obstacle Detection and Avoidance Robot
  Controller: Arduino UNO
  Sensor: HC-SR04 ultrasonic distance sensor
  Motor driver: L298N
  Drive: 2 DC geared motors (differential drive)

  PIN CONNECTIONS
  HC-SR04:
    VCC -> 5V, GND -> GND, TRIG -> D9, ECHO -> D10

  L298N:
    ENA -> D5 (PWM), IN1 -> D2, IN2 -> D3
    IN3 -> D4, IN4 -> D7, ENB -> D6 (PWM)
    L298N motor supply -> suitable motor battery
    L298N GND -> battery negative AND Arduino GND (common ground)
    OUT1/OUT2 -> left motor; OUT3/OUT4 -> right motor

  IMPORTANT:
  - Do not power DC motors from the Arduino 5V pin.
  - Use a battery suited to the motors and driver.
  - Remove ENA/ENB jumpers on many L298N boards to use PWM speed control.
  - Check your particular L298N board's logic-power arrangement.
*/

const byte TRIG_PIN = 9;
const byte ECHO_PIN = 10;

const byte ENA = 5;
const byte IN1 = 2;
const byte IN2 = 3;
const byte IN3 = 4;
const byte IN4 = 7;
const byte ENB = 6;

const int MOTOR_SPEED = 160;       // 0 to 255
const int TURN_SPEED = 165;        // 0 to 255
const int OBSTACLE_DISTANCE = 20;  // centimeters
const unsigned long ECHO_TIMEOUT = 25000UL;

void setMotorSpeeds(int leftSpeed, int rightSpeed) {
  // Positive = forward, negative = reverse, zero = stop.
  leftSpeed = constrain(leftSpeed, -255, 255);
  rightSpeed = constrain(rightSpeed, -255, 255);

  digitalWrite(IN1, leftSpeed >= 0 ? HIGH : LOW);
  digitalWrite(IN2, leftSpeed >= 0 ? LOW : HIGH);
  digitalWrite(IN3, rightSpeed >= 0 ? HIGH : LOW);
  digitalWrite(IN4, rightSpeed >= 0 ? LOW : HIGH);

  analogWrite(ENA, abs(leftSpeed));
  analogWrite(ENB, abs(rightSpeed));
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  setMotorSpeeds(MOTOR_SPEED, MOTOR_SPEED);
}

void moveBackward() {
  setMotorSpeeds(-MOTOR_SPEED, -MOTOR_SPEED);
}

void turnRight() {
  // Pivot turn: left wheel forward, right wheel backward.
  setMotorSpeeds(TURN_SPEED, -TURN_SPEED);
}

long readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(3);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, ECHO_TIMEOUT);
  if (duration == 0) {
    return 400; // No echo: treat as no nearby obstacle.
  }
  return (long)(duration * 0.0343 / 2.0);
}

void setup() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  pinMode(ENB, OUTPUT);

  stopMotors();
  Serial.begin(9600);
  Serial.println(F("Obstacle Detection Robot ready."));
}

void loop() {
  long distance = readDistanceCm();

  Serial.print(F("Distance: "));
  Serial.print(distance);
  Serial.println(F(" cm"));

  if (distance > 0 && distance <= OBSTACLE_DISTANCE) {
    stopMotors();
    delay(250);

    moveBackward();
    delay(400);

    stopMotors();
    delay(150);

    turnRight();
    delay(450);

    stopMotors();
    delay(150);
  } else {
    moveForward();
  }

  delay(60);
}
