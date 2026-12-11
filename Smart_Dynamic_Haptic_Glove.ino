/*
  Smart Dynamic Haptic Glove - starter firmware scaffold

  IMPORTANT:
  - This is a starting point, not a complete universal implementation.
  - Verify your exact ESP32 board, ADC pins, IMU model, voltage levels,
    and motor driver before wiring or uploading.
  - Flex sensors should normally be connected as voltage dividers.
  - Use a transistor/MOSFET driver for the vibration motor; do not assume
    a GPIO can power the motor directly.
  - Add an IMU library and implement readImu() for your selected module.

  Example serial output: HELLO
  You can later replace Serial output with Bluetooth or Wi-Fi messaging.
*/

#include <Arduino.h>

// ---- EDIT THESE PINS FOR YOUR BOARD ----
const int FLEX_PINS[] = {34, 35, 32, 33, 36}; // Example ESP32 ADC-capable pins
const size_t FLEX_COUNT = sizeof(FLEX_PINS) / sizeof(FLEX_PINS[0]);
const int MOTOR_PIN = 25;                     // Example pin to motor-driver input

// ---- CALIBRATION PLACEHOLDERS ----
// Replace with measured values from your own voltage-divider circuit.
// ADC ranges depend on board and configuration.
int flexStraight[FLEX_COUNT] = {3000, 3000, 3000, 3000, 3000};
int flexBent[FLEX_COUNT]     = {1800, 1800, 1800, 1800, 1800};

struct ImuData {
  float ax = 0, ay = 0, az = 0;
  float gx = 0, gy = 0, gz = 0;
};

int readFlex(size_t index) {
  return analogRead(FLEX_PINS[index]);
}

ImuData readImu() {
  // TODO: Read accelerometer and gyroscope using the library
  // matching your actual IMU board (for example, MPU6050).
  return ImuData{};
}

float normalizedBend(int raw, int straightValue, int bentValue) {
  if (straightValue == bentValue) return 0.0f;
  float value = (float)(raw - straightValue) /
                (float)(bentValue - straightValue);
  return constrain(value, 0.0f, 1.0f);
}

void sendRecognizedText(const String& message) {
  // Starter output over USB serial.
  // TODO: Replace/add Bluetooth or Wi-Fi transport as required.
  Serial.println(message);
}

void pulseHaptic(unsigned long durationMs = 120) {
  // MOTOR_PIN should drive a suitable transistor/MOSFET driver.
  digitalWrite(MOTOR_PIN, HIGH);
  delay(durationMs);
  digitalWrite(MOTOR_PIN, LOW);
}

String classifyGesture(const float bend[]) {
  /*
    TODO: Replace these illustrative rules with calibrated rules
    for gestures you have actually measured.

    Values are normalized from 0.0 (straight) to 1.0 (bent).
    This example is deliberately only a placeholder.
  */
  bool allMostlyStraight = true;
  for (size_t i = 0; i < FLEX_COUNT; i++) {
    if (bend[i] > 0.30f) allMostlyStraight = false;
  }

  if (allMostlyStraight) return "OPEN_HAND";
  return ""; // Empty means no configured gesture matched.
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12); // ESP32-specific; adjust for other boards.
  pinMode(MOTOR_PIN, OUTPUT);
  digitalWrite(MOTOR_PIN, LOW);

  for (size_t i = 0; i < FLEX_COUNT; i++) {
    pinMode(FLEX_PINS[i], INPUT);
  }

  Serial.println("Smart Dynamic Haptic Glove - starting");
}

void loop() {
  int raw[FLEX_COUNT];
  float bend[FLEX_COUNT];

  for (size_t i = 0; i < FLEX_COUNT; i++) {
    raw[i] = readFlex(i);
    bend[i] = normalizedBend(raw[i], flexStraight[i], flexBent[i]);
  }

  ImuData imu = readImu(); // Placeholder until IMU driver is added.
  (void)imu;               // Avoid unused-variable warning in scaffold.

  String gesture = classifyGesture(bend);

  if (gesture.length() > 0) {
    sendRecognizedText(gesture);
    pulseHaptic();
    delay(500); // Basic debounce; replace with robust state handling.
  }

  delay(50);
}
