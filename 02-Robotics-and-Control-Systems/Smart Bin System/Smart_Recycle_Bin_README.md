# Smart Recycle Bin using Arduino Uno

## Project overview
This prototype automatically opens a bin lid when a hand or person approaches. An Arduino Uno reads an HC-SR04 ultrasonic sensor and controls a servo motor.

**Scope:** This design automates the lid only. It does not identify or sort plastic, paper, metal, or other waste.

## Objectives
- Provide touch-free access to a waste bin.
- Demonstrate ultrasonic distance sensing.
- Control a servo motor with Arduino Uno.
- Promote hygienic waste disposal and recycling awareness.

## Components
- Arduino Uno
- HC-SR04 ultrasonic sensor
- SG90 micro servo (for a very light lid; use a suitably stronger servo if needed)
- Jumper wires
- Breadboard (optional)
- Regulated 5 V servo supply, if required
- Lightweight bin lid, hinge and servo linkage
- USB cable

## Wiring

| Component pin | Connection |
|---|---|
| HC-SR04 VCC | Arduino 5V |
| HC-SR04 GND | Arduino GND |
| HC-SR04 TRIG | Arduino D10 |
| HC-SR04 ECHO | Arduino D11 |
| Servo signal (orange/yellow) | Arduino D9 |
| Servo VCC (red) | Regulated 5 V supply |
| Servo GND (brown/black) | Supply GND and Arduino GND |

**Servo power:** A servo may draw more current than the Arduino 5 V pin can safely provide. Use a separate regulated 5 V supply with adequate current capacity when necessary. Connect its GND to Arduino GND. Do not tie two 5 V sources together unless the power arrangement is designed for it.

## Arduino sketch

Use the standard Arduino `Servo` library.

```cpp
#include <Servo.h>

const int trigPin = 10;
const int echoPin = 11;
const int servoPin = 9;

const int openAngle = 90;       // Adjust for your lid
const int closedAngle = 0;      // Adjust for your lid
const int triggerDistance = 20; // centimetres
const unsigned long openTime = 3000;

Servo lidServo;
bool lidIsOpen = false;
unsigned long openedAt = 0;

float readDistanceCm() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  unsigned long duration = pulseIn(echoPin, HIGH, 30000UL);
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;
}

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  lidServo.attach(servoPin);
  lidServo.write(closedAngle);
  Serial.begin(9600);
}

void loop() {
  float distance = readDistanceCm();

  if (distance > 0 && distance <= triggerDistance) {
    lidServo.write(openAngle);
    lidIsOpen = true;
    openedAt = millis();
  }

  if (lidIsOpen && millis() - openedAt >= openTime) {
    if (distance < 0 || distance > triggerDistance) {
      lidServo.write(closedAngle);
      lidIsOpen = false;
    } else {
      openedAt = millis();
    }
  }

  if (distance > 0) {
    Serial.print("Distance: ");
    Serial.print(distance);
    Serial.println(" cm");
  } else {
    Serial.println("No valid distance reading");
  }
  delay(100);
}
```

## Working principle
1. The HC-SR04 sends an ultrasonic pulse and measures its echo time.
2. The Arduino converts the echo duration into distance.
3. At or below 20 cm (default), the servo moves to the open angle.
4. The lid remains open while an object is detected nearby.
5. When the approach area is clear, the lid closes after the hold interval.

## Calibration and testing
- Aim the sensor toward the approach area; ensure the moving lid does not obstruct it.
- Adjust `triggerDistance` for the bin's mounting position.
- Adjust `openAngle` and `closedAngle` to match the linkage.
- Test the servo without the lid first. Do not force it against mechanical stops.
- If the Arduino resets or the servo jitters, check the supply capacity and common ground.
- Open Serial Monitor at 9600 baud to view distance readings.

## Limitations and future improvements
The ultrasonic sensor detects proximity only; it cannot identify waste type. Add material-identification sensors and separate compartments if sorting is required. Other extensions include a fill-level sensor, buzzer, display, or wireless monitoring.

## Safety
Use a lightweight lid, secure the linkage, keep fingers clear of moving parts, and verify power polarity and voltage before connecting the servo.
