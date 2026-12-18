#include <Servo.h>

namespace Config {
  constexpr uint8_t SERVO_PIN = 9;
  constexpr uint8_t GATE_CLOSED_ANGLE = 0;
  constexpr uint8_t GATE_OPEN_ANGLE = 90;

  constexpr unsigned long PULSE_TIMEOUT_US = 30000UL; // ~5 m max range
  constexpr unsigned long POLL_INTERVAL_MS = 250UL;
  constexpr unsigned int FREE_SLOT_THRESHOLD_CM = 10;
}

struct UltrasonicSensor {
  uint8_t trigPin;
  uint8_t echoPin;
};

constexpr UltrasonicSensor SLOTS[] = {
  {2, 3}, // Slot 1
  {4, 5}, // Slot 2
};
constexpr size_t SLOT_COUNT = sizeof(SLOTS) / sizeof(SLOTS[0]);

Servo gateServo;
bool gateIsOpen = false;
int lastReportedSlots = -1;
unsigned long lastPollMs = 0;

int readDistanceCm(const UltrasonicSensor& sensor) {
  digitalWrite(sensor.trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(sensor.trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(sensor.trigPin, LOW);

  const unsigned long duration = pulseIn(sensor.echoPin, HIGH, Config::PULSE_TIMEOUT_US);
  if (duration == 0) {
    return -1; // Timeout / out of range
  }
  return static_cast<int>((duration * 0.0343f) / 2.0f);
}

void setGateOpen(bool open) {
  if (open == gateIsOpen) {
    return;
  }
  gateIsOpen = open;
  gateServo.write(open ? Config::GATE_OPEN_ANGLE : Config::GATE_CLOSED_ANGLE);
  Serial.println(open ? F("Gate Open") : F("Parking Full - Gate Closed"));
}

void setup() {
  Serial.begin(9600);

  for (size_t i = 0; i < SLOT_COUNT; ++i) {
    pinMode(SLOTS[i].trigPin, OUTPUT);
    pinMode(SLOTS[i].echoPin, INPUT);
  }

  gateServo.attach(Config::SERVO_PIN);
  gateServo.write(Config::GATE_CLOSED_ANGLE);
  Serial.println(F("Smart Parking System Started"));
}

void loop() {
  const unsigned long now = millis();
  if (now - lastPollMs < Config::POLL_INTERVAL_MS) {
    return;
  }
  lastPollMs = now;

  int freeSlots = 0;
  for (size_t i = 0; i < SLOT_COUNT; ++i) {
    const int distanceCm = readDistanceCm(SLOTS[i]);
    // Treat timeouts as out-of-range/clear only if appropriate for your mounting
    if (distanceCm < 0 || distanceCm > static_cast<int>(Config::FREE_SLOT_THRESHOLD_CM)) {
      ++freeSlots;
    }
  }

  if (freeSlots != lastReportedSlots) {
    lastReportedSlots = freeSlots;
    Serial.print(F("Available Slots: "));
    Serial.println(freeSlots);
  }

  setGateOpen(freeSlots > 0);
}
