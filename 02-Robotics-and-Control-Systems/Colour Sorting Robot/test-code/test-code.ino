#include <DHT.h>

#define DHTPIN 8
#define DHTTYPE DHT11

#define BUTTON_PIN 9
#define RELAY_PIN 10

DHT dht(DHTPIN, DHTTYPE);

float temperature;
bool personSitting;

void setup() {
  Serial.begin(9600);

  dht.begin();

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(RELAY_PIN, OUTPUT);

  // Fan OFF initially
  digitalWrite(RELAY_PIN, HIGH);
}

void loop() {

  temperature = dht.readTemperature();

  // Button pressed = person sitting
  personSitting = (digitalRead(BUTTON_PIN) == LOW);

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" C | Person: ");

  if (personSitting) {
    Serial.println("Sitting");
  } else {
    Serial.println("Not Sitting");
  }

  // Fan control
  if (personSitting && temperature > 25.0) {
    digitalWrite(RELAY_PIN, LOW);   // Fan ON
    Serial.println("Fan: ON");
  } 
  else {
    digitalWrite(RELAY_PIN, HIGH);  // Fan OFF
    Serial.println("Fan: OFF");
  }

  delay(1000);
}