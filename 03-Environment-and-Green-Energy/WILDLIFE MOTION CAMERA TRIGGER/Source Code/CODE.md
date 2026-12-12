#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <ArduCAM.h>
#include "memorysaver.h"

// Select OV2640 Mini 2MP Plus in memorysaver.h
#if !defined(OV2640_MINI_2MP_PLUS)
#error Enable OV2640_MINI_2MP_PLUS in memorysaver.h
#endif

#define PIR_PIN 2
#define CAMERA_CS 7
#define SD_CS 9

#define COOLDOWN 5000UL
#define CAPTURE_TIMEOUT 10000UL

ArduCAM myCAM(OV2640, CAMERA_CS);

unsigned long lastCapture = 0;

// Find a filename that does not already exist.
void createFilename(char *filename) {
  for (int i = 1; i <= 9999; i++) {
    sprintf(filename, "PHOTO%04d.JPG", i);

    if (!SD.exists(filename)) {
      return;
    }
  }

  strcpy(filename, "FULL.TXT");
}

// Capture image and save it to SD card.
bool capturePhoto() {

  char filename[16];

  createFilename(filename);

  if (SD.exists(filename)) {
    Serial.println("No free filename!");
    return false;
  }

  File imageFile = SD.open(filename, FILE_WRITE);

  if (!imageFile) {
    Serial.println("File creation failed!");
    return false;
  }

  // Prepare camera FIFO.
  digitalWrite(SD_CS, HIGH);
  myCAM.flush_fifo();
  myCAM.clear_fifo_flag();

  // Start image capture.
  myCAM.start_capture();

  unsigned long startTime = millis();

  while (!myCAM.get_bit(ARDUCHIP_TRIG, CAP_DONE_MASK)) {
    if (millis() - startTime > CAPTURE_TIMEOUT) {
      Serial.println("Camera timeout!");
      imageFile.close();
      SD.remove(filename);
      myCAM.clear_fifo_flag();
      return false;
    }
  }

  Serial.println("Image captured!");

  uint32_t length = myCAM.read_fifo_length();

  if (length == 0 || length >= MAX_FIFO_SIZE) {
    Serial.println("Invalid image size!");
    imageFile.close();
    SD.remove(filename);
    myCAM.clear_fifo_flag();
    return false;
  }

  // Read JPEG data from camera FIFO.
  uint8_t buffer[256];
  uint8_t temp = 0;
  uint8_t previous = 0;
  uint16_t index = 0;
  bool jpegStarted = false;
  bool jpegFinished = false;

  myCAM.CS_LOW();
  myCAM.set_fifo_burst();

  while (length--) {

    previous = temp;
    temp = SPI.transfer(0x00);

    // Detect JPEG start marker: FF D8
    if (!jpegStarted) {
      if (previous == 0xFF && temp == 0xD8) {
        jpegStarted = true;
        buffer[index++] = previous;
        buffer[index++] = temp;
      }
    }
    else {

      buffer[index++] = temp;

      // Detect JPEG end marker: FF D9
      if (previous == 0xFF && temp == 0xD9) {
        jpegFinished = true;
      }
    }

    // Write buffer to SD card.
    if (index == sizeof(buffer) || jpegFinished) {

      myCAM.CS_HIGH();

      size_t written = imageFile.write(buffer, index);

      if (written != index) {
        Serial.println("SD write error!");
        imageFile.close();
        SD.remove(filename);
        myCAM.clear_fifo_flag();
        return false;
      }

      index = 0;

      if (jpegFinished) {
        break;
      }

      digitalWrite(SD_CS, HIGH);
      myCAM.CS_LOW();
      myCAM.set_fifo_burst();
    }
  }

  myCAM.CS_HIGH();

  imageFile.close();
  myCAM.clear_fifo_flag();

  if (!jpegStarted || !jpegFinished) {
    Serial.println("Incomplete JPEG image!");
    SD.remove(filename);
    return false;
  }

  Serial.print("Photo saved: ");
  Serial.println(filename);

  return true;
}

void setup() {

  pinMode(PIR_PIN, INPUT);

  pinMode(CAMERA_CS, OUTPUT);
  pinMode(SD_CS, OUTPUT);

  // Keep hardware SS as OUTPUT for SPI master mode.
  pinMode(10, OUTPUT);
  digitalWrite(10, HIGH);

  digitalWrite(CAMERA_CS, HIGH);
  digitalWrite(SD_CS, HIGH);

  Serial.begin(115200);
  Wire.begin();
  SPI.begin();

  Serial.println("Wildlife Camera Starting");

  // Reset camera controller.
  myCAM.write_reg(0x07, 0x80);
  delay(100);
  myCAM.write_reg(0x07, 0x00);
  delay(100);

  // Check camera SPI connection.
  myCAM.write_reg(ARDUCHIP_TEST1, 0x55);

  if (myCAM.read_reg(ARDUCHIP_TEST1) != 0x55) {
    Serial.println("Camera SPI error!");
    while (1);
  }

  Serial.println("Camera SPI OK");

  // Check OV2640 camera sensor.
  uint8_t vid, pid;

  myCAM.wrSensorReg8_8(0xFF, 0x01);
  myCAM.rdSensorReg8_8(OV2640_CHIPID_HIGH, &vid);
  myCAM.rdSensorReg8_8(OV2640_CHIPID_LOW, &pid);

  if (vid != 0x26 || (pid != 0x41 && pid != 0x42)) {
    Serial.println("OV2640 not detected!");
    while (1);
  }

  Serial.println("OV2640 detected");

  // Initialize SD card.
  digitalWrite(CAMERA_CS, HIGH);

  if (!SD.begin(SD_CS)) {
    Serial.println("SD card initialization failed!");
    while (1);
  }

  Serial.println("SD card ready");

  // Configure camera for JPEG photographs.
  digitalWrite(SD_CS, HIGH);

  myCAM.set_format(JPEG);
  myCAM.InitCAM();
  myCAM.OV2640_set_JPEG_size(OV2640_800x600);
  myCAM.clear_fifo_flag();

  Serial.println("Wildlife camera ready");
  Serial.println("Waiting for movement...");
}

void loop() {

  if (digitalRead(PIR_PIN) == HIGH) {

    if (millis() - lastCapture >= COOLDOWN) {

      Serial.println("Motion detected!");

      lastCapture = millis();

      capturePhoto();

      Serial.println("Waiting for next movement...");
    }
  }
}