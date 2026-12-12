# Public Transport Tracker --- Arduino UNO + GPS + SD Card

## Overview

A low-cost vehicle location logger for a public transport demonstration.
A GPS receiver obtains the vehicle's position and Arduino UNO writes
valid location records to a microSD card as `TRACK.CSV`.

## Features

-   Reads GPS latitude and longitude.
-   Records GPS UTC date and time.
-   Records speed in km/h and satellite count.
-   Saves data locally in CSV format for later analysis in Excel.
-   Displays status messages through the Serial Monitor.

## Hardware

-   Arduino UNO
-   GPS receiver (example: NEO-6M breakout)
-   microSD card reader module and microSD card
-   Jumper wires
-   Suitable regulated power supply / USB power bank
-   Optional: enclosure, switch, and status LED

## Wiring

### GPS receiver

  GPS pin   Arduino UNO
  --------- ---------------------------------------------------
  TX        D4
  GND       GND
  VCC       Supply specified for the exact GPS breakout board
  RX        Leave unconnected for this receive-only example

The GPS module's TX pin sends data to Arduino D4. The GPS RX pin is not
needed. If you later connect Arduino TX to GPS RX, use appropriate 5
V-to-3.3 V level shifting unless the breakout explicitly supports 5 V
logic.

### microSD module (SPI)

  SD module pin   Arduino UNO
  --------------- --------------------------------------------------
  CS / SS         D10
  MOSI / DI       D11
  MISO / DO       D12
  SCK / CLK       D13
  GND             GND
  VCC             According to the SD breakout board specification

Use a microSD breakout with a regulator and level shifting if powering
it from the UNO's 5 V rail. A bare microSD socket is 3.3 V logic and
must not be connected directly to 5 V signals.

## Software setup

1.  Install Arduino IDE.
2.  Install the **TinyGPSPlus** library using Library Manager.
3.  Select **Arduino UNO** and the correct COM port.
4.  Upload the sketch in the project documentation.
5.  Open Serial Monitor at 9600 baud.
6.  Test outdoors with a clear view of the sky; first GPS fix can take
    some time.

## Output

The sketch creates `TRACK.CSV` on the microSD card with these columns:

`Date_UTC, Time_UTC, Latitude, Longitude, Speed_kmph, Satellites`

Open the CSV file in Excel or another spreadsheet application. GPS
date/time is UTC, not local Indian Standard Time.

## Important limitations

-   This is an **offline data logger**, not a live passenger information
    system.
-   GPS reception may be weak indoors, in tunnels, or between tall
    buildings.
-   Speed from GPS can fluctuate at very low speeds or while stationary.
-   The sample sketch logs at most one record per second and
    opens/closes the file for each record to reduce the chance of losing
    buffered data.
-   The Arduino UNO has limited RAM and storage; keep the project
    simple.

## Safety and responsible use

Use this as a supervised educational prototype. Secure the electronics
in an insulated enclosure, avoid interfering with vehicle controls or
safety systems, and use an approved power source. Obtain permission
before installing equipment in an actual public transport vehicle. Do
not publish identifiable passenger information or track a vehicle
without authorization.

## Possible future upgrades

-   GSM module for sending location to a remote server.
-   Wi-Fi / IoT dashboard for live map display where connectivity is
    available.
-   RTC module as a backup time source.
-   OLED display for local coordinates and speed.
-   Route-stop database to estimate arrival at known stops.
