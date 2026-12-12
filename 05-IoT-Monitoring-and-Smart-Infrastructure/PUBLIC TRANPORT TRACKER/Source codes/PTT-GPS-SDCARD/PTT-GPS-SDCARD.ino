// with GPS and sd module 


#include <SoftwareSerial.h>
#include <TinyGPSPlus.h>
#include <SPI.h>
#include <SD.h>

// ---------------- GPS ----------------
SoftwareSerial gpsSerial(4, 3);
// Arduino RX = D4
// Arduino TX = D3

TinyGPSPlus gps;

// ---------------- SD CARD ----------------
const int SD_CS = 10;

File dataFile;

unsigned long lastLogTime = 0;

// Log data every 5 seconds
const unsigned long LOG_INTERVAL = 5000;

// ------------------------------------------------
void setup() {

  Serial.begin(9600);

  gpsSerial.begin(9600);

  Serial.println("GPS + SD Card Vehicle Tracker");
  Serial.println("Initializing SD card...");

  // Initialize SD card
  if (!SD.begin(SD_CS)) {

    Serial.println("SD Card initialization FAILED!");

    while (1);
  }

  Serial.println("SD Card initialized successfully.");

  // Create/open GPS log file
  dataFile = SD.open("gps_log.csv", FILE_WRITE);

  if (dataFile) {

    // Add header only if file is empty
    if (dataFile.size() == 0) {

      dataFile.println(
        "Latitude,Longitude,Speed_kmph,Satellites,Date,Time"
      );
    }

    dataFile.close();

  } else {

    Serial.println("Error opening gps_log.csv");
  }

  Serial.println("GPS Tracker Ready");
}

// ------------------------------------------------
void loop() {

  // Read GPS data
  while (gpsSerial.available()) {

    gps.encode(gpsSerial.read());
  }

  // Display new GPS data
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

    Serial.println("-------------------------");
  }

  // Save GPS data every 5 seconds
  if (millis() - lastLogTime >= LOG_INTERVAL) {

    lastLogTime = millis();

    if (gps.location.isValid()) {

      saveGPSData();

    } else {

      Serial.println("Waiting for valid GPS location...");
    }
  }
}

// ------------------------------------------------
void saveGPSData() {

  dataFile = SD.open("gps_log.csv", FILE_WRITE);

  if (!dataFile) {

    Serial.println("Error opening GPS log file!");
    return;
  }

  // Latitude
  dataFile.print(gps.location.lat(), 6);
  dataFile.print(",");

  // Longitude
  dataFile.print(gps.location.lng(), 6);
  dataFile.print(",");

  // Speed
  dataFile.print(gps.speed.kmph(), 1);
  dataFile.print(",");

  // Satellites
  dataFile.print(gps.satellites.value());
  dataFile.print(",");

  // Date
  if (gps.date.isValid()) {

    dataFile.print(gps.date.day());
    dataFile.print("/");
    dataFile.print(gps.date.month());
    dataFile.print("/");
    dataFile.print(gps.date.year());
  }

  dataFile.print(",");

  // Time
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

  dataFile.close();

  Serial.println("GPS data saved to SD card.");
}