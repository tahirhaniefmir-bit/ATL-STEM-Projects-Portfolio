// with GSM plus GPS 

#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>

// ---------------- GPS ----------------
SoftwareSerial gpsSerial(4, 3);   // Arduino RX = D4, TX = D3
TinyGPSPlus gps;

// ---------------- GSM ----------------
SoftwareSerial gsmSerial(7, 8);   // Arduino RX = D7, TX = D8

// Enter the mobile number where you want to receive SMS
const char PHONE_NUMBER[] = "+91XXXXXXXXXX";

// Send SMS every 60 seconds
const unsigned long SMS_INTERVAL = 60000;
unsigned long lastSMSTime = 0;

// ------------------------------------------------
void setup() {

  Serial.begin(9600);

  gpsSerial.begin(9600);
  gsmSerial.begin(9600);

  Serial.println("Public Transport GPS + GSM Tracker");
  Serial.println("Initializing GSM...");

  delay(3000);

  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("AT+CMGF=1");       // SMS text mode
  delay(1000);

  gsmSerial.println("AT+CSCS=\"GSM\"");
  delay(1000);

  Serial.println("System Ready");
}

// ------------------------------------------------
void loop() {

  // Read GPS continuously
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  // Send SMS every 60 seconds if GPS location is available
  if (millis() - lastSMSTime >= SMS_INTERVAL) {

    lastSMSTime = millis();

    if (gps.location.isValid()) {

      sendLocationSMS();

    } else {

      Serial.println("GPS location not available yet.");
    }
  }

  // Display GPS information on Serial Monitor
  if (gps.location.isUpdated()) {

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Speed: ");
    Serial.print(gps.speed.kmph());
    Serial.println(" km/h");

    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());

    Serial.println("-----------------------");
  }
}

// ------------------------------------------------
void sendLocationSMS() {

  double latitude = gps.location.lat();
  double longitude = gps.location.lng();

  float speed = gps.speed.kmph();
  int satellites = gps.satellites.value();

  Serial.println("Sending SMS...");

  gsmSerial.println("AT+CMGF=1");
  delay(500);

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(PHONE_NUMBER);
  gsmSerial.println("\"");

  delay(1000);

  gsmSerial.println("PUBLIC TRANSPORT TRACKER");

  gsmSerial.print("Latitude: ");
  gsmSerial.println(latitude, 6);

  gsmSerial.print("Longitude: ");
  gsmSerial.println(longitude, 6);

  gsmSerial.print("Speed: ");
  gsmSerial.print(speed, 1);
  gsmSerial.println(" km/h");

  gsmSerial.print("Satellites: ");
  gsmSerial.println(satellites);

  gsmSerial.print("Google Maps: https://maps.google.com/?q=");
  gsmSerial.print(latitude, 6);
  gsmSerial.print(",");
  gsmSerial.println(longitude, 6);

  // End SMS
  gsmSerial.write(26);

  delay(5000);

  Serial.println("SMS sent.");
}