#include <Servo.h>
Servo gateServo;
// Ultrasonic Sensor Pins
const int trig1 = 2;
const int echo1 = 3;

const int trig2 = 4;
const int echo2 = 5;

// Servo Motor Pin
const int servoPin = 9;

long duration;
int distance1, distance2;
int freeSlots;

void setup() {
  Serial.begin(9600);

  // Sensor 1
  pinMode(trig1, OUTPUT);
  pinMode(echo1, INPUT);

  // Sensor 2
  pinMode(trig2, OUTPUT);
  pinMode(echo2, INPUT);

  // Servo Setup
  gateServo.attach(servoPin);
  gateServo.write(0); // Gate Closed

  Serial.println("Smart Parking System Started");
}

// Function to Measure Distance
int getDistance(int trigPin, int echoPin) {

  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);

  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);

  int distance = duration * 0.034 / 2;

  return distance;
}

void loop() {

  // Read Sensor Distances
  distance1 = getDistance(trig1, echo1);
  distance2 = getDistance(trig2, echo2);

  freeSlots = 0;

  // Slot 1 Check
  if (distance1 > 10) {
    freeSlots++;
  }

  // Slot 2 Check
  if (distance2 > 10) {
    freeSlots++;
  }

  // Display Available Slots
  Serial.print("Available Slots: ");
  Serial.println(freeSlots);

  // Gate Control
  if (freeSlots > 0) {
    gateServo.write(90); // Open Gate
    Serial.println("Gate Open");
  } 
  else {
    gateServo.write(0); // Close Gate
    Serial.println("Parking Full - Gate Closed");
  }

  delay(1000);
}
