# Automated Pet Feeder (Arduino UNO)

An Arduino-based scheduled pet feeder using an Arduino UNO, DS3231
real-time clock (RTC), servo motor, mechanical dispensing wheel, and
food container.

## Project overview

The DS3231 keeps time and the Arduino checks the configured feeding
schedule. At a scheduled time, the servo rotates the dispensing wheel to
release a portion of dry food, then returns the wheel to its home
position.

> **Important:** This is a prototype, not a life-support device. Test it
> under supervision with the intended food before relying on it. Do not
> use it as the only source of food for an animal. Verify portion size,
> prevent jams, and provide a backup feeding plan.

## Hardware

-   Arduino UNO
-   DS3231 RTC module
-   Hobby servo compatible with the wheel's load (for example, an
    appropriately sized metal-gear servo)
-   Mechanical dispensing wheel and mounting hardware
-   Food container / hopper
-   Regulated 5 V servo supply with adequate current capacity
-   Jumper wires and a common ground
-   Optional: external 5 V supply, power switch, enclosure, and status
    LED

## Wiring

  Module / signal   Arduino UNO
  ----------------- --------------------------------------------
  DS3231 VCC        5V (confirm module specification)
  DS3231 GND        GND
  DS3231 SDA        A4
  DS3231 SCL        A5
  Servo signal      D9
  Servo positive    External regulated 5 V supply recommended
  Servo ground      External supply GND and Arduino GND joined

**Power note:** Do not power a loaded servo from the UNO 5 V pin. Use a
regulated supply sized for the servo's stall/current demand. Connect the
supply ground to Arduino GND. Check the servo's voltage rating and the
RTC board pinout before powering.

## Software requirements

-   Arduino IDE
-   `RTClib` library by Adafruit (Library Manager)
-   `Servo` library (included with the Arduino IDE)

## Configuration

Open `Automated_Pet_Feeder.ino` and adjust: - `FEED_HOUR_1`,
`FEED_MINUTE_1` and the second/third schedule entries. -
`SERVO_HOME_ANGLE` and `SERVO_DISPENSE_ANGLE` to match the mechanical
wheel. - `DISPENSE_HOLD_MS` to control how long the wheel stays in the
dispense position.

The example schedule is 08:00, 14:00, and 20:00 (24-hour time). Set
unused feed slots to `-1` in the sketch. The code records the last feed
date and slot in RAM, preventing repeated dispensing during the same
minute while powered. A reset or power loss clears this RAM-only
protection; for a production feeder, store a date/slot record in EEPROM
and add jam/low-food detection.

## Build and test

1.  Assemble the wheel and hopper so food flows freely and the wheel
    cannot pinch paws or fingers.
2.  Wire the RTC to I2C and the servo signal to D9. Use a separate servo
    supply and common ground.
3.  Install Adafruit RTClib in Arduino IDE.
4.  Upload the sketch. If the RTC has lost power or its time is invalid,
    set the clock once using the compile-time timestamp in the sketch
    (see `RTC.adjust(...)` comment).
5.  Open Serial Monitor at 9600 baud and verify the RTC time and feed
    events.
6.  Test the servo without food first. Adjust the home and dispense
    angles to avoid binding or hitting mechanical stops.
7.  Run repeated supervised tests using the actual dry food. Measure the
    delivered portion and adjust the wheel geometry / dwell time.
8.  Confirm the schedule across midnight and after a power cycle.

## Limitations and safety

-   Designed for dry kibble or similarly free-flowing food; wet food can
    spoil or clog.
-   The example has no weight sensor, jam detector, low-food sensor, lid
    sensor, battery backup, or remote monitoring.
-   Servo angle and dwell time do not guarantee a fixed mass of food.
    Portion size depends on kibble size, hopper pressure, wheel
    geometry, and friction.
-   Keep electronics away from food, moisture, and animal access. Use a
    stable enclosure and strain relief.
-   A mechanical jam can stall and overheat a servo. Use a suitable
    servo, avoid hard stops, and supervise testing.
-   Check the feeder daily and maintain a manual backup feeding method.

## Troubleshooting

  -----------------------------------------------------------------------
  Symptom                             Checks
  ----------------------------------- -----------------------------------
  RTC not detected / time incorrect   Check SDA=A4, SCL=A5, power,
                                      ground, and I2C wiring; set the
                                      clock.

  Servo jitters or UNO resets         Use a separate regulated servo
                                      supply; join grounds; check current
                                      capacity.

  No food dispensed                   Check wheel alignment, hopper
                                      outlet, food size, and dispense
                                      angle.

  Too much / too little food          Adjust wheel pocket size and
                                      mechanical geometry; calibrate by
                                      weighing multiple portions.

  Repeated feeding                    Ensure the controller stays
                                      powered; note that the sample's
                                      duplicate guard is RAM-only.
  -----------------------------------------------------------------------

## License

Use and modify this educational project at your own risk. Review
component datasheets and local animal-welfare requirements before
deployment.
