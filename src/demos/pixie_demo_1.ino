#include <Arduino.h>

// GPIO pin connected to MOSFET gate resistor
const int KEY_PIN = 13;

// Keying interval in milliseconds
const int KEY_INTERVAL = 50;

void setup() {
  // Initialize serial communication
  Serial.begin(115200);

  // Configure GPIO13 as an output
  pinMode(KEY_PIN, OUTPUT);

  // Start with transmitter OFF
  digitalWrite(KEY_PIN, LOW);

  Serial.println("Pixie Keying System Initialized");
}

void loop() {
  // Turn transmitter ON
  digitalWrite(KEY_PIN, HIGH);
  Serial.println("TX ON");

  // Keep transmitter ON for 100 ms
  delay(KEY_INTERVAL);

  // Turn transmitter OFF
  digitalWrite(KEY_PIN, LOW);
  Serial.println("TX OFF");

  // Keep transmitter OFF for 100 ms
  delay(KEY_INTERVAL);
}