# IoT-Based Smart Energy Meter Using Arduino Uno and Wi-Fi

## 1. Project overview

This is an educational single-phase AC energy-monitoring and
load-control prototype. An Arduino Uno reads voltage and current sensor
waveforms, estimates electrical parameters, accumulates energy, and
exchanges data with an ESP8266 Wi-Fi module. A mobile-friendly web
dashboard displays live readings and history. An appropriately rated,
isolated relay switches a demonstration bulb.

**Important:** This is not a certified billing meter. Accuracy depends
on synchronized sampling, analogue design, calibration, and installation
quality.

## 2. Features

-   AC RMS voltage and current measurement.
-   Real power (W), apparent power (VA), power factor and energy
    (Wh/kWh), provided waveform sampling and calibration are implemented
    correctly.
-   Optional local OLED display and temperature monitoring.
-   Wi-Fi data transmission to a web API and mobile dashboard.
-   Authenticated remote ON/OFF control of a demonstration bulb.
-   Expandable alerts and data logging.

## 3. System block diagram

``` text
                 SINGLE-PHASE AC SUPPLY
                           |
              +------------+-------------+
              |                          |
      ZMPT101B voltage sensor      Relay contacts ---- Bulb/load
              |                          ^
              v                          |
          Arduino Uno ---------------- Relay module
              ^
              |
     SCT-013 current sensor
 (around ONE insulated load conductor)
              |
       UART (level shifted)
              |
       ESP8266 Wi-Fi module
              |
        Wi-Fi router/hotspot
              |
         HTTP(S) API/server
              |
     Mobile-friendly dashboard
```

## 4. Operating principle

1.  The voltage sensor provides a scaled, isolated representation of the
    AC voltage waveform.
2.  The SCT-013 current transformer senses load current without direct
    electrical contact. Clamp it around one insulated conductor only,
    not line and neutral together.
3.  The Arduino samples voltage and current waveforms, corrects offsets,
    applies calibration, and calculates RMS values and power.
4.  Real power is the average instantaneous product v(t) × i(t).
    Apparent power is Vrms × Irms; power factor is real power divided by
    apparent power.
5.  Energy is accumulated by integrating real power over time and
    converting Wh to kWh.
6.  The Arduino sends readings to the ESP8266. The ESP8266 posts them to
    an API; the phone dashboard displays the results.
7.  An authenticated dashboard command is passed to the Arduino, which
    drives the relay to switch the bulb.

## 5. Suggested hardware

  -----------------------------------------------------------------------
  Component               Suggested part          Purpose
  ----------------------- ----------------------- -----------------------
  Controller              Arduino Uno R3          Sensor sampling,
                                                  calculations and relay
                                                  logic

  Wi-Fi                   ESP8266 ESP-01 /        Wireless networking and
                          ESP-01S                 API communication

  Voltage sensor          ZMPT101B isolated AC    AC voltage waveform
                          voltage module          sensing

  Current sensor          SCT-013 model selected  Non-invasive current
                          for expected current    measurement

  Load switch             Opto-isolated relay     Bulb ON/OFF
                          module, suitable        
                          contact rating          

  Display                 0.96-inch I2C OLED      Local readings
                          (optional)              

  Temperature             DS18B20 (optional)      Enclosure/component
                                                  temperature

  Supply                  Regulated 5 V for Uno   Power
                          and stable 3.3 V supply 
                          for ESP8266             

  Logic interface         5 V-to-3.3 V level      UART compatibility
                          shifter                 

  Protection              Correctly rated fuse,   Electrical protection
                          holder, insulated       
                          terminals and enclosure 
  -----------------------------------------------------------------------

See the companion Excel component list for quantities and notes.

## 6. Electrical and logic notes

-   Uno GPIO/UART is 5 V; ESP8266 logic is 3.3 V and is **not 5 V
    tolerant**. Level-shift Uno TX before it reaches ESP8266 RX.
-   Use a stable external 3.3 V regulator for the ESP8266, with adequate
    peak-current capacity (a supply rated for at least 500 mA is a
    practical starting point); do not power it from the Uno 3.3 V pin.
-   Connect grounds only on the low-voltage side as required by the
    interface. Never connect mains line or neutral to Arduino ground.
-   Confirm the exact SCT-013 variant. Current-output models require a
    correctly designed burden and bias network; some voltage-output
    models include a burden. Never leave a current-output CT secondary
    open while it is clamped around a live conductor.
-   For real power and power factor, sample voltage and current
    waveforms together and calculate instantaneous power. Vrms × Irms
    alone is apparent power, not real power.
-   Verify relay input polarity (active-LOW or active-HIGH) and
    configure it OFF during boot and communication failure.
-   Do not use a solderless breadboard for mains wiring.

## 7. Suggested dashboard values

Voltage (V RMS), current (A RMS), real power (W), apparent power (VA),
power factor, energy (kWh), relay/bulb state, Wi-Fi/device status, and
optional temperature and daily/weekly/monthly energy charts.

## 8. Example API data

The firmware and server must agree on endpoint names, authentication and
field names. Example JSON:

``` json
{
  "device_id": "energy-meter-01",
  "voltage_v": 230.4,
  "current_a": 0.42,
  "real_power_w": 82.1,
  "apparent_power_va": 96.8,
  "power_factor": 0.85,
  "energy_kwh": 0.0124,
  "relay": "ON"
}
```

Illustrative routes (replace with your own server): -
`POST https://your-domain.example/api/readings` --- submit readings. -
`GET https://your-domain.example/api/readings/latest` --- retrieve
latest readings. - `POST https://your-domain.example/api/relay` ---
request relay state.

The `.example` domain is a placeholder, not a live API. Use HTTPS where
possible, API tokens, input validation and authenticated relay commands.
Never publish Wi-Fi credentials or API secrets.

## 9. Suggested firmware sequence

1.  Initialize sensors, serial links and display; set relay to safe OFF
    state.
2.  Sample voltage/current waveforms and apply offset and calibration.
3.  Calculate RMS values and real power over complete AC cycles.
4.  Integrate real power over elapsed time to update energy.
5.  Send readings from Uno to ESP8266 using a defined serial message
    format.
6.  ESP8266 connects/reconnects to Wi-Fi and posts readings
    periodically.
7.  Validate authenticated relay commands and pass valid commands to
    Uno.
8.  On communication loss, keep the relay in its configured safe state.

## 10. Testing and calibration

-   Test low-voltage circuits with AC disconnected.
-   Verify sensor output range, ADC bias and offset.
-   Compare readings against trusted reference instruments under
    qualified supervision.
-   Calibrate scale and phase error for real power and power factor.
-   Test API upload, invalid credentials, Wi-Fi/server loss and
    recovery.
-   Verify relay default-OFF behavior after reset and power
    interruption.
-   Validate energy accumulation over a measured time interval.

## 11. Safety

**Mains electricity can cause fatal electric shock and fire.** All
mains-side assembly, wiring, fuse selection, relay installation,
enclosure design and energized testing must be performed by a qualified
person in accordance with local electrical rules. Use an isolated
sensing module, a non-invasive CT installed around one insulated
conductor, a properly rated relay, suitable fuse, strain relief and a
closed flame-retardant enclosure. Keep mains wiring physically separated
from Arduino/ESP wiring. Never touch exposed mains wiring while
energized. Do not connect this prototype to a household installation or
use it for billing without appropriate certification.

## 12. Future enhancements

-   RTC for timestamped records and microSD logging for Wi-Fi outages.
-   Energy-cost estimate using a configurable tariff (not a utility
    bill).
-   Alerts for overload, abnormal voltage and high temperature.
-   MQTT support, user login and role-based relay control.
-   A dedicated energy-measurement IC/module for improved measurement
    performance.

## 13. Limitations

A basic Uno with separate voltage/current modules needs careful analogue
design, synchronized sampling, calibration and firmware. A dedicated
energy-measurement IC/module may simplify accurate measurement while Uno
handles control and ESP8266 handles networking.
