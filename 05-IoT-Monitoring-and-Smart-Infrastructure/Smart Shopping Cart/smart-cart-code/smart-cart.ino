#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>
#include <stdlib.h>
#include <string.h>

// ========== OLED ==========
Adafruit_SH1106G display(128, 64, &Wire, -1);

const byte OLED_ADDRESS = 0x3C;

// ========== COMPONENT PINS ==========
const byte buzzerPin = 3;
const byte ledPin = 4;

// ========== SERIAL BUFFER ==========
char receivedData[100];
byte dataIndex = 0;

// ========== STARTUP SCREEN ==========
void showStartupScreen() {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 10);
  display.println(F("SMART SHOPPING CART"));

  display.setCursor(0, 30);
  display.println(F("JNV Anantnag"));

  display.setCursor(0, 45);
  display.println(F("Waiting for product"));

  display.display();
}

// ========== PRODUCT SCREEN ==========
void showProduct(const char *product,
                 const char *price,
                 const char *total) {
  display.clearDisplay();
  display.setTextColor(SH110X_WHITE);
  display.setTextSize(1);

  display.setCursor(0, 0);
  display.println(F("SMART SHOPPING CART"));

  display.drawLine(0, 11, 127, 11, SH110X_WHITE);

  display.setCursor(0, 17);
  display.print(F("Item: "));
  display.println(product);

  display.setCursor(0, 31);
  display.print(F("Price: Rs "));
  display.println(price);

  display.setCursor(0, 46);
  display.print(F("Total: Rs "));
  display.println(total);

  display.display();
}

// ========== BEEP AND FLASH ==========
void beepAndFlash() {
  digitalWrite(ledPin, HIGH);
  digitalWrite(buzzerPin, HIGH);

  delay(100);

  digitalWrite(ledPin, LOW);
  digitalWrite(buzzerPin, LOW);
}

// ========== PROCESS PRODUCT ==========
void processMessage(char *message) {
  // Remove spaces at the beginning and end.
  while (*message == ' ' || *message == '\t') {
    message++;
  }

  size_t length = strlen(message);

  while (length > 0 &&
         (message[length - 1] == ' ' ||
          message[length - 1] == '\t')) {
    message[--length] = '\0';
  }

  Serial.print(F("Received: "));
  Serial.println(message);

  // Expected format: Product|Price|Total
  char *firstSeparator = strchr(message, '|');

  if (firstSeparator == NULL) {
    Serial.println(F("ERROR: Missing first |"));
    return;
  }

  *firstSeparator = '\0';

  char *price = firstSeparator + 1;
  char *secondSeparator = strchr(price, '|');

  if (secondSeparator == NULL) {
    Serial.println(F("ERROR: Missing second |"));
    return;
  }

  *secondSeparator = '\0';

  char *total = secondSeparator + 1;
  char *product = message;

  if (product[0] == '\0' ||
      price[0] == '\0' ||
      total[0] == '\0') {
    Serial.println(F("ERROR: Empty product data"));
    return;
  }

  // Display received information.
  showProduct(product, price, total);

  // Confirm successful product receipt.
  beepAndFlash();

  Serial.print(F("Product: "));
  Serial.println(product);

  Serial.print(F("Price: Rs "));
  Serial.println(price);

  Serial.print(F("Total: Rs "));
  Serial.println(total);

  Serial.println(F("--------------------"));
}

// ========== SETUP ==========
void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(ledPin, OUTPUT);

  digitalWrite(buzzerPin, LOW);
  digitalWrite(ledPin, LOW);

  Serial.begin(9600);

  // IMPORTANT: Same initialization sequence
  // as the successful OLED test.
  Wire.begin();

  if (!display.begin(OLED_ADDRESS, true)) {
    Serial.println(F("OLED initialization failed!"));
    while (true) {
      delay(100);
    }
  }

  showStartupScreen();

  Serial.println(F("Smart Shopping Cart Ready"));
  Serial.println(F("Format: Product|Price|Total"));
  Serial.println(F("Example: Biscuit|20|20"));
}

// ========== MAIN LOOP ==========
void loop() {
  while (Serial.available() > 0) {
    char incomingChar = Serial.read();

    if (incomingChar == '\n') {
      receivedData[dataIndex] = '\0';

      if (dataIndex > 0) {
        processMessage(receivedData);
      }

      dataIndex = 0;
    }
    else if (incomingChar != '\r') {
      if (dataIndex < sizeof(receivedData) - 1) {
        receivedData[dataIndex++] = incomingChar;
      }
      else {
        // Discard an oversized message.
        dataIndex = 0;
        Serial.println(F("ERROR: Message too long"));
      }
    }
  }
}
