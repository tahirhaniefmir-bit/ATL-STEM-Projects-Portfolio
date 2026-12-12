# Obstacle Detection and Avoidance Robot

## Project overview
This Arduino UNO robot detects objects in front of it using an HC-SR04 ultrasonic sensor. When an object is closer than the configured threshold, the robot stops, reverses briefly, and pivots right before checking the path again.

## Assumed hardware design
This project package uses an Arduino UNO, HC-SR04 ultrasonic sensor, L298N dual H-bridge motor driver, two DC geared motors, a two-wheel robot chassis with caster, and a suitable battery pack. The sensor is mounted facing forward.

## Components
- Arduino UNO
- HC-SR04 ultrasonic distance sensor
- L298N dual H-bridge motor driver
- 2 DC geared motors and wheels
- Robot chassis and caster wheel
- Battery pack suitable for the motors/driver
- Jumper wires and mounting hardware

## Wiring

### HC-SR04 to Arduino UNO
| HC-SR04 | Arduino UNO |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D9 |
| ECHO | D10 |

### L298N to Arduino UNO
| L298N | Arduino UNO |
|---|---|
| ENA | D5 (PWM) |
| IN1 | D2 |
| IN2 | D3 |
| IN3 | D4 |
| IN4 | D7 |
| ENB | D6 (PWM) |
| GND | GND (common ground) |

Connect the left motor to OUT1/OUT2 and the right motor to OUT3/OUT4. Connect the motor battery to the L298N motor supply input according to the driver board's markings and voltage requirements. Join battery negative, L298N GND, and Arduino GND. Do not power the motors from the Arduino 5V pin.

On many L298N modules, remove the ENA and ENB jumper caps when using the Arduino PWM connections for speed control. Board variants differ; check the markings and documentation for your module.

## Software setup
1. Install the Arduino IDE.
2. Open `Obstacle_Detection_Robot.ino`.
3. Select Arduino UNO and the correct serial port.
4. Upload the sketch. No external Arduino library is required.
5. Open Serial Monitor at 9600 baud to observe measured distance.

## How it works
1. The HC-SR04 sends an ultrasonic pulse and measures its echo time.
2. The Arduino converts echo duration into an approximate distance in centimeters.
3. If distance is greater than the threshold, both motors drive forward.
4. If an obstacle is at or within the threshold, the robot stops, reverses, pivots right, and resumes sensing.

## Adjustable settings
- `OBSTACLE_DISTANCE`: detection threshold in centimeters (default 20).
- `MOTOR_SPEED` and `TURN_SPEED`: motor PWM values from 0 to 255.
- Reverse and turn durations are set by the `delay()` values in `loop()`.

## Calibration and testing
Raise the robot so its wheels are clear of the floor for the first motor-direction test. Confirm that both wheels move the robot forward; if one is reversed, swap that motor's two output wires or adjust its direction logic. Test at low speed in an open area, then adjust threshold and maneuver timings. Keep hands clear of wheels and gears.

## Troubleshooting
- **No distance readings / readings remain very large:** Check HC-SR04 VCC, GND, TRIG and ECHO wiring.
- **Motors do not run:** Check motor battery, driver enable jumpers, motor wiring and common ground.
- **Robot turns instead of moving forward:** One motor's polarity/direction is reversed.
- **Arduino resets when motors start:** Use a suitable separate motor supply, ensure common ground, and add appropriate supply decoupling.
- **Unexpected behavior:** Check for loose connections and test sensor readings in Serial Monitor.

## Limitations and safety
The basic sketch uses a single forward-facing sensor and a fixed right-turn maneuver. It does not map the environment or guarantee collision avoidance; soft, angled, narrow, or acoustically absorbent objects may be missed. Use in a supervised, clear test area. Keep motor power within component ratings and never connect motors directly to Arduino I/O pins.
