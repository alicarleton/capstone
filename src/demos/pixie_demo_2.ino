
#include <Arduino.h>
#include <math.h>

// ==========================================
// USER ADJUSTABLE SETTINGS
// ==========================================

const float TARGET_FREQ = 870.0;  // Received tone (Hz)
const int SAMPLE_RATE = 16000;    // Samples per second
const int WINDOW_MS = 5;          // Detection window (ms)

const float THRESHOLD_ON = 100.0;
const float THRESHOLD_OFF = 70.0;

// Raspberry Pi Pico H pins
const int ADC_PIN = A0;           // GP26 (physical pin 31)
const int OUTPUT_PIN = 15;        // GP15 (physical pin 20)

const bool DEBUG_SERIAL = true;

// ==========================================
// GOERTZEL INITIALIZATION
// ==========================================

const int NUM_SAMPLES = SAMPLE_RATE * WINDOW_MS / 1000;

uint16_t samples[NUM_SAMPLES];

float coefficient;
bool detected = false;

void setup() {
  Serial.begin(115200);

  pinMode(ADC_PIN, INPUT);
  pinMode(OUTPUT_PIN, OUTPUT);

  digitalWrite(OUTPUT_PIN, LOW);

  analogReadResolution(12);

  float omega = 2.0 * PI * TARGET_FREQ / SAMPLE_RATE;
  coefficient = 2.0 * cosf(omega);
}

void loop() {

  // 1. Collect ADC samples
  uint32_t startTime = micros();
  uint32_t sum = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {

    uint32_t sampleTime =
        startTime + (i * 1000000UL) / SAMPLE_RATE;

    while ((int32_t)(micros() - sampleTime) < 0) {
      // Wait for next sampling instant
    }

    samples[i] = analogRead(ADC_PIN);
    sum += samples[i];
  }

  // 2. Remove DC bias
  float mean = (float)sum / NUM_SAMPLES;

  // 3. Goertzel recurrence
  float q0 = 0;
  float q1 = 0;
  float q2 = 0;

  for (int i = 0; i < NUM_SAMPLES; i++) {

    float sample = samples[i] - mean;

    q0 = sample + coefficient * q1 - q2;

    q2 = q1;
    q1 = q0;
  }

  // 4. Calculate normalized magnitude
  float power = q1 * q1 + q2 * q2
                - coefficient * q1 * q2;

  float magnitude =
      2.0 * sqrtf(fmaxf(power, 0.0f)) / NUM_SAMPLES;

  // 5. Binary detection with hysteresis
  if (!detected && magnitude >= THRESHOLD_ON) {
    detected = true;
  }
  else if (detected && magnitude <= THRESHOLD_OFF) {
    detected = false;
  }

  // 6. Output binary signal
  digitalWrite(OUTPUT_PIN, detected ? HIGH : LOW);

  // 7. Optional serial debugging
  static uint32_t lastPrint = 0;

  if (DEBUG_SERIAL && millis() - lastPrint >= 50) {
    lastPrint = millis();

    Serial.print("Magnitude:");
    Serial.print(magnitude);

    Serial.print("\tON_Threshold:");
    Serial.print(THRESHOLD_ON);

    Serial.print("\tOFF_Threshold:");
    Serial.print(THRESHOLD_OFF);

    Serial.print("\tDetected:");
    Serial.println(detected ? 1000 : 0);
  }
}