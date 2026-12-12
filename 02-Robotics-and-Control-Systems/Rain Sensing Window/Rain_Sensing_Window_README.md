# Rain-Sensing Automatic Window

## Project Overview

This project uses an Arduino UNO, a rain sensor module, and a servo
motor to operate a lightweight model window. When rain is detected, the
servo pulls the window closed. When the sensor is dry, the servo moves
the window open.

## Components

-   Arduino UNO -- 1
-   Rain sensor module (sensor plate and control board) -- 1
-   SG90 micro servo or suitable servo for a lightweight model -- 1
-   External regulated 5 V servo supply, rated for the servo current --
    1
-   Breadboard -- 1
-   Jumper wires -- as required
-   Lightweight hinged window model and servo linkage -- 1 set
-   USB cable -- 1

## Wiring

  Component pin                  Arduino / supply connection
  ------------------------------ -------------------------------------
  Rain sensor VCC                Arduino 5V (check module rating)
  Rain sensor GND                Arduino GND
  Rain sensor DO                 Arduino D2
  Servo signal (orange/yellow)   Arduino D9
  Servo VCC (red)                External regulated 5V positive
  Servo GND (brown/black)        External supply GND and Arduino GND

Connect the external servo supply ground to Arduino GND (common ground).
Do not power the servo from the UNO 5V pin if it causes resets or
unstable operation.

## Working

1.  The rain sensor plate detects water droplets.
2.  The sensor module changes its digital output.
3.  Arduino reads the output on D2.
4.  When rain is detected, the servo moves to the calibrated
    closed-window angle.
5.  When the sensor is dry, the servo moves to the open-window angle.

Many common rain modules output LOW when wet, but this can vary. Verify
the sensor output and change `RAIN_DETECTED_STATE` if required.

## Arduino Sketch

``` cpp
#include <Servo.h>

const byte RAIN_PIN = 2;
const byte SERVO_PIN = 9;

// Common rain modules often output LOW when wet.
// Change to HIGH if your module behaves the opposite way.
const byte RAIN_DETECTED_STATE = LOW;

const int WINDOW_OPEN_ANGLE = 0;
const int WINDOW_CLOSED_ANGLE = 90;

Servo windowServo;
int currentPosition = -1;

void setup() {
  Serial.begin(9600);
  pinMode(RAIN_PIN, INPUT);

  windowServo.attach(SERVO_PIN);
  windowServo.write(WINDOW_OPEN_ANGLE);
  currentPosition = WINDOW_OPEN_ANGLE;

  Serial.println("Rain-sensing window ready");
}

void loop() {
  byte sensorState = digitalRead(RAIN_PIN);
  bool raining = (sensorState == RAIN_DETECTED_STATE);

  if (raining && currentPosition != WINDOW_CLOSED_ANGLE) {
    Serial.println("Rain detected: closing window");
    windowServo.write(WINDOW_CLOSED_ANGLE);
    currentPosition = WINDOW_CLOSED_ANGLE;
  }
  else if (!raining && currentPosition != WINDOW_OPEN_ANGLE) {
    Serial.println("Sensor dry: opening window");
    windowServo.write(WINDOW_OPEN_ANGLE);
    currentPosition = WINDOW_OPEN_ANGLE;
  }

  delay(250);
}
```

## Testing and Calibration

1.  Upload the sketch and open Serial Monitor at 9600 baud.
2.  Check the digital output with the sensor plate dry and with a few
    drops of water.
3.  Confirm whether wet is LOW or HIGH; set `RAIN_DETECTED_STATE`
    accordingly.
4.  Test the servo linkage with a lightweight model window.
5.  Adjust `WINDOW_OPEN_ANGLE` and `WINDOW_CLOSED_ANGLE` to prevent
    mechanical strain.

## Safety

-   Use a low-voltage miniature model for classroom demonstration.
-   Keep the Arduino, breadboard, servo, and power connections dry. Only
    the sensor plate should be exposed to droplets.
-   Use a lightweight model window; do not attach a small hobby servo to
    a full-size real window.
-   Disconnect power before changing wiring or adjusting the linkage.

## Possible Improvements

-   Add repeated sensor readings or a delay to reduce false triggers.
-   Add an LED to indicate rain detection.
-   For a real window, use a properly rated actuator, weatherproof
    electronics, obstruction detection, and suitable safety controls.
