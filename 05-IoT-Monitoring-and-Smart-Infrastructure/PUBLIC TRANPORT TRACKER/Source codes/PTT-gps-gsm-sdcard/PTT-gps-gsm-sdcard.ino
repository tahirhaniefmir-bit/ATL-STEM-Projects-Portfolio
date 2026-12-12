// ======================================================
// GPS + GSM + SD CARD PUBLIC TRANSPORT TRACKER
// Arduino UNO
// ======================================================

#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <SPI.h>
#include <SD.h>

// ======================================================
// GPS MODULE
// GPS TX -> Arduino D4
// GPS RX -> Arduino D3
// ======================================================

SoftwareSerial gpsSerial(4, 3);
TinyGPSPlus gps;

// ======================================================
// GSM MODULE
// GSM TX -> Arduino D7
// GSM RX -> Arduino D8
// ======================================================

SoftwareSerial gsmSerial(7, 8);

// Mobile number for SMS
const char PHONE_NUMBER[] = "+91XXXXXXXXXX";

// Send SMS every 60 seconds
const unsigned long SMS_INTERVAL = 60000;
unsigned long lastSMSTime = 0;

// ======================================================
// SD CARD MODULE
// CS -> D10
// MOSI -> D11
// MISO -> D12
// SCK -> D13
// ======================================================

const int SD_CS = 10;

File dataFile;

// Save GPS data every 5 seconds
const unsigned long LOG_INTERVAL = 5000;
unsigned long lastLogTime = 0;

// ======================================================
// SETUP
// ======================================================

void setup() {

  Serial.begin(9600);

  // Start GPS
  gpsSerial.begin(9600);

  // Start GSM
  gsmSerial.begin(9600);

  Serial.println("=================================");
  Serial.println("GPS + GSM + SD CARD TRACKER");
  Serial.println("=================================");

  // ----------------------------------------------------
  // Initialize SD Card
  // ----------------------------------------------------

  Serial.println("Initializing SD card...");

  if (!SD.begin(SD_CS)) {

    Serial.println("SD Card initialization FAILED!");

  } 
  else {

    Serial.println("SD Card initialized successfully.");

    // Create/open GPS log file
    dataFile = SD.open("gps_log.csv", FILE_WRITE);

    if (dataFile) {

      // Write header only if file is empty
      if (dataFile.size() == 0) {

        dataFile.println(
          "Latitude,Longitude,Speed_kmph,Satellites,Date,Time"
        );

      }

      dataFile.close();

      Serial.println("GPS log file ready.");

    } 
    else {

      Serial.println("Error opening gps_log.csv");

    }
  }

  // ----------------------------------------------------
  // Initialize GSM
  // ----------------------------------------------------

  Serial.println("Initializing GSM...");

  delay(3000);

  gsmSerial.println("AT");
  delay(1000);

  gsmSerial.println("AT+CMGF=1");
  delay(1000);

  gsmSerial.println("AT+CSCS=\"GSM\"");
  delay(1000);

  Serial.println("GSM initialized.");

  Serial.println("---------------------------------");
  Serial.println("System Ready");
  Serial.println("---------------------------------");
}

// ======================================================
// MAIN LOOP
// ======================================================

void loop() {

  // ----------------------------------------------------
  // READ GPS CONTINUOUSLY
  // ----------------------------------------------------

  while (gpsSerial.available()) {

    gps.encode(gpsSerial.read());

  }

  // ----------------------------------------------------
  // DISPLAY GPS INFORMATION
  // ----------------------------------------------------

  if (gps.location.isUpdated()) {

    Serial.println();
    Serial.println("GPS DATA");

    Serial.print("Latitude: ");
    Serial.println(gps.location.lat(), 6);

    Serial.print("Longitude: ");
    Serial.println(gps.location.lng(), 6);

    Serial.print("Speed: ");
    Serial.print(gps.speed.kmph(), 1);
    Serial.println(" km/h");

    Serial.print("Satellites: ");
    Serial.println(gps.satellites.value());

    if (gps.date.isValid()) {

      Serial.print("Date: ");
      Serial.print(gps.date.day());
      Serial.print("/");
      Serial.print(gps.date.month());
      Serial.print("/");
      Serial.println(gps.date.year());

    }

    if (gps.time.isValid()) {

      Serial.print("Time: ");

      if (gps.time.hour() < 10)
        Serial.print("0");

      Serial.print(gps.time.hour());
      Serial.print(":");

      if (gps.time.minute() < 10)
        Serial.print("0");

      Serial.print(gps.time.minute());
      Serial.print(":");

      if (gps.time.second() < 10)
        Serial.print("0");

      Serial.println(gps.time.second());

    }

    Serial.println("---------------------------------");
  }

  // ----------------------------------------------------
  // SAVE GPS DATA TO SD EVERY 5 SECONDS
  // ----------------------------------------------------

  if (millis() - lastLogTime >= LOG_INTERVAL) {

    lastLogTime = millis();

    if (gps.location.isValid()) {

      saveGPSData();

    } 
    else {

      Serial.println("Waiting for valid GPS location...");

    }
  }

  // ----------------------------------------------------
  // SEND SMS EVERY 60 SECONDS
  // ----------------------------------------------------

  if (millis() - lastSMSTime >= SMS_INTERVAL) {

    lastSMSTime = millis();

    if (gps.location.isValid()) {

      sendLocationSMS();

    } 
    else {

      Serial.println("GPS location not available for SMS.");

    }
  }
}

// ======================================================
// SAVE GPS DATA TO SD CARD
// ======================================================

void saveGPSData() {

  dataFile = SD.open("gps_log.csv", FILE_WRITE);

  if (!dataFile) {

    Serial.println("Error opening GPS log file!");

    return;
  }

  // ----------------------------------------------------
  // Latitude
  // ----------------------------------------------------

  dataFile.print(gps.location.lat(), 6);
  dataFile.print(",");

  // ----------------------------------------------------
  // Longitude
  // ----------------------------------------------------

  dataFile.print(gps.location.lng(), 6);
  dataFile.print(",");

  // ----------------------------------------------------
  // Speed
  // ----------------------------------------------------

  dataFile.print(gps.speed.kmph(), 1);
  dataFile.print(",");

  // ----------------------------------------------------
  // Satellites
  // ----------------------------------------------------

  dataFile.print(gps.satellites.value());
  dataFile.print(",");

  // ----------------------------------------------------
  // Date
  // ----------------------------------------------------

  if (gps.date.isValid()) {

    dataFile.print(gps.date.day());
    dataFile.print("/");

    dataFile.print(gps.date.month());
    dataFile.print("/");

    dataFile.print(gps.date.year());

  }

  dataFile.print(",");

  // ----------------------------------------------------
  // Time
  // ----------------------------------------------------

  if (gps.time.isValid()) {

    if (gps.time.hour() < 10)
      dataFile.print("0");

    dataFile.print(gps.time.hour());
    dataFile.print(":");

    if (gps.time.minute() < 10)
      dataFile.print("0");

    dataFile.print(gps.time.minute());
    dataFile.print(":");

    if (gps.time.second() < 10)
      dataFile.print("0");

    dataFile.print(gps.time.second());

  }

  // New line
  dataFile.println();

  // Close file
  dataFile.close();

  Serial.println("GPS data saved to SD card.");

}

// ======================================================
// SEND LOCATION SMS USING GSM
// ======================================================

void sendLocationSMS() {

  double latitude = gps.location.lat();
  double longitude = gps.location.lng();

  float speed = gps.speed.kmph();
  int satellites = gps.satellites.value();

  Serial.println();
  Serial.println("Sending location SMS...");

  // ----------------------------------------------------
  // Set SMS text mode
  // ----------------------------------------------------

  gsmSerial.println("AT+CMGF=1");

  delay(500);

  // ----------------------------------------------------
  // Select receiver
  // ----------------------------------------------------

  gsmSerial.print("AT+CMGS=\"");
  gsmSerial.print(PHONE_NUMBER);
  gsmSerial.println("\"");

  delay(1000);

  // ----------------------------------------------------
  // SMS CONTENT
  // ----------------------------------------------------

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

  // Google Maps link
  gsmSerial.print("Google Maps: https://maps.google.com/?q=");
  gsmSerial.print(latitude, 6);
  gsmSerial.print(",");
  gsmSerial.println(longitude, 6);

  // ----------------------------------------------------
  // CTRL+Z = End SMS
  // ----------------------------------------------------

  gsmSerial.write(26);

  delay(5000);

  Serial.println("SMS sent.");
  Serial.println("---------------------------------");

}