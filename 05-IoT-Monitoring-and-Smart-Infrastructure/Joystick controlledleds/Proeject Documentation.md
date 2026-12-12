# PROJECT DOCUMENTATION
# Joystick-Controlled LEDs Using Arduino Nano

## 1. Introduction

A joystick is an input device that can detect movement in two directions: horizontal (X-axis) and vertical (Y-axis).

This project uses an Arduino Nano and a joystick module to control five LEDs. Each LED represents a particular joystick position: Up, Right, Left, Centre, or Down.

The Arduino reads the analog values from the joystick and activates the corresponding LED according to the programmed conditions.

## 2. Problem Statement

Understanding how input devices control electronic outputs is an important part of electronics and robotics.

This project demonstrates a simple directional control system in which joystick movement is converted into visual indications using LEDs.

## 3. Aim

To develop a joystick-controlled LED system using Arduino Nano that detects five joystick positions and activates the corresponding LED.

## 4. Objectives

- Interface a joystick module with Arduino Nano.
- Read analog X-axis and Y-axis values.
- Identify the centre position.
- Detect up, down, left, and right movement.
- Control five LEDs according to joystick position.
- Display sensor readings through the Serial Monitor.

## 5. Components Required

1. Arduino Nano – 1
2. Joystick Module – 1
3. LEDs – 5
4. 220Ω Resistors – 5
5. Breadboard – 1
6. Jumper Wires – As required
7. USB Cable – 1

## 6. Block Diagram

**Joystick Module → Arduino Nano → Direction Detection → Five LEDs**

The joystick provides analog input signals to the Arduino Nano. The Arduino processes these values and activates the LED corresponding to the detected joystick position.

## 7. Working Principle

### Step 1: Joystick Input

The joystick module provides two analog output signals:

- VRx: Horizontal movement (X-axis).
- VRy: Vertical movement (Y-axis).

### Step 2: Analog Reading

Arduino Nano reads the two signals using:

- A0 for X-axis.
- A1 for Y-axis.

The standard Arduino Nano analog reading range is 0 to 1023.

### Step 3: Centre Calibration

The supplied program uses the following calibrated centre values:

- `CENTER_X = 785`
- `CENTER_Y = 785`

The difference between the current reading and the calibrated centre is calculated as:

- `dx = xValue - CENTER_X`
- `dy = yValue - CENTER_Y`

### Step 4: Dead-Zone Detection

The program uses:

`DEAD_ZONE = 120`

When both the absolute X difference and absolute Y difference are within 120, the joystick is considered to be at the centre position and the middle LED turns ON.

### Step 5: Horizontal Movement

When the absolute horizontal difference is greater than or equal to the absolute vertical difference, the program checks horizontal movement.

- If `dx > 120`, the Right LED turns ON.
- If `dx < -120`, the Left LED turns ON.

### Step 6: Vertical Movement

When the vertical difference is greater than the horizontal difference:

- If `dy > 120`, the Up LED turns ON.
- If `dy < -120`, the Down LED turns ON.

The direction of the vertical readings depends on the joystick module's physical orientation. If the LEDs respond in the opposite direction, the vertical conditions may need to be reversed.

### Step 7: LED Control

Before identifying the new position, the program switches all five LEDs OFF. It then activates only the LED corresponding to the detected direction.

### Step 8: Serial Monitor

The program displays:

- X-axis reading
- Y-axis reading
- DX difference
- DY difference

The Serial Monitor baud rate is 9600.

## 8. Circuit Connections

### Joystick to Arduino Nano

| Joystick Pin | Arduino Nano Pin |
|---|---|
| VCC | 5V, if supported |
| GND | GND |
| VRx | A0 |
| VRy | A1 |
| SW | Not connected |

### Five LEDs to Arduino Nano

| LED | Arduino Nano Pin |
|---|---|
| Up LED | D2 |
| Right LED | D3 |
| Left LED | D4 |
| Middle LED | D5 |
| Down LED | D6 |

Connect each LED anode to its assigned Arduino pin through a 220Ω resistor. Connect each LED cathode to GND.

## 9. Arduino Source Code

```cpp
/*
  FIVE LED JOYSTICK CONTROL
  Board: Arduino Nano

  Centre calibration:
  X = 785
  Y = 785
*/

#define JOY_X A0
#define JOY_Y A1

#define LED_UP     2
#define LED_RIGHT  3
#define LED_LEFT   4
#define LED_MIDDLE 5
#define LED_DOWN   6

#define CENTER_X 785
#define CENTER_Y 785

#define DEAD_ZONE 120

void allLEDsOFF() {
  digitalWrite(LED_UP, LOW);
  digitalWrite(LED_RIGHT, LOW);
  digitalWrite(LED_LEFT, LOW);
  digitalWrite(LED_MIDDLE, LOW);
  digitalWrite(LED_DOWN, LOW);
}

void setup() {

  pinMode(LED_UP, OUTPUT);
  pinMode(LED_RIGHT, OUTPUT);
  pinMode(LED_LEFT, OUTPUT);
  pinMode(LED_MIDDLE, OUTPUT);
  pinMode(LED_DOWN, OUTPUT);

  Serial.begin(9600);

  allLEDsOFF();
}

void loop() {

  int xValue = analogRead(JOY_X);
  int yValue = analogRead(JOY_Y);

  int dx = xValue - CENTER_X;
  int dy = yValue - CENTER_Y;

  allLEDsOFF();

  // Centre position
  if (abs(dx) <= DEAD_ZONE &&
      abs(dy) <= DEAD_ZONE) {

    digitalWrite(LED_MIDDLE, HIGH);
  }

  // Horizontal movement
  else if (abs(dx) >= abs(dy)) {

    if (dx > DEAD_ZONE) {
      digitalWrite(LED_RIGHT, HIGH);
    }
    else if (dx < -DEAD_ZONE) {
      digitalWrite(LED_LEFT, HIGH);
    }
  }

  // Vertical movement
  else {

    if (dy > DEAD_ZONE) {
      digitalWrite(LED_UP, HIGH);
    }
    else if (dy < -DEAD_ZONE) {
      digitalWrite(LED_DOWN, HIGH);
    }
  }

  Serial.print("X: ");
  Serial.print(xValue);

  Serial.print(" | Y: ");
  Serial.print(yValue);

  Serial.print(" | DX: ");
  Serial.print(dx);

  Serial.print(" | DY: ");
  Serial.println(dy);

  delay(50);
}
```

## 10. Program Explanation

| Code | Purpose |
|---|---|
| `JOY_X A0` | Reads the joystick X-axis |
| `JOY_Y A1` | Reads the joystick Y-axis |
| `LED_UP 2` | Assigns D2 to the Up LED |
| `LED_RIGHT 3` | Assigns D3 to the Right LED |
| `LED_LEFT 4` | Assigns D4 to the Left LED |
| `LED_MIDDLE 5` | Assigns D5 to the Middle LED |
| `LED_DOWN 6` | Assigns D6 to the Down LED |
| `CENTER_X 785` | Defines the calibrated X centre |
| `CENTER_Y 785` | Defines the calibrated Y centre |
| `DEAD_ZONE 120` | Defines the permitted centre variation |
| `analogRead()` | Reads analog joystick values |
| `allLEDsOFF()` | Switches all five LEDs OFF |
| `delay(50)` | Adds a 50-millisecond delay |

## 11. Direction and LED Output Table

| Joystick Position | LED Activated |
|---|---|
| Centre | Middle LED |
| Right | Right LED |
| Left | Left LED |
| Up | Up LED |
| Down | Down LED |

The supplied program selects the dominant axis for diagonal joystick movement. Therefore, only one directional LED is activated at a time.

## 12. Testing Procedure

1. Connect the joystick module to Arduino Nano.
2. Connect the five LEDs through their individual 220Ω resistors.
3. Upload the Arduino program.
4. Open the Serial Monitor at 9600 baud.
5. Observe the X-axis and Y-axis readings.
6. Move the joystick in each direction.
7. Verify that the corresponding LED turns ON.
8. Release the joystick and check the centre LED.

## 13. Applications

- Joystick-based robot control.
- Directional navigation systems.
- Interactive electronic models.
- Gaming controller demonstrations.
- Robotics and embedded systems education.
- Basic human-machine interface projects.

## 14. Advantages

- Simple and easy to build.
- Low-cost components.
- Five-position directional indication.
- Demonstrates analog input processing.
- Provides visual feedback.
- Adjustable calibration and dead-zone values.

## 15. Limitations

- Only five LED indications are provided.
- Diagonal movements are assigned to the dominant axis.
- The centre calibration values may vary between joystick modules.
- The project does not control motors or other external devices.

## 16. Future Improvements

- Add diagonal movement detection.
- Add an OLED display for direction indication.
- Add a buzzer for audio feedback.
- Control a robot car using the joystick.
- Add servo motor control.
- Develop a wireless joystick controller.

## 17. Conclusion

The Joystick-Controlled LEDs project demonstrates how an analog joystick can be used as an input device to control multiple LEDs through Arduino Nano.

It provides practical knowledge of analog input, directional movement detection, centre calibration, dead-zone logic, and digital output control.

The project is suitable for ATL exhibitions and STEM learning activities.