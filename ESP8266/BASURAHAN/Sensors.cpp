#include "Sensors.h"

// ================= ULTRASONIC =================
UltrasonicSensor::UltrasonicSensor(uint8_t trig, uint8_t echo) {
  trigPin = trig;
  echoPin = echo;
}

void UltrasonicSensor::begin() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
}

long UltrasonicSensor::getDistanceCM() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return -1;

  return duration * 0.034 / 2;
}

int UltrasonicSensor::getFillLevel(long distance) {
  if (distance < 0) return 0;
  if (distance > 20) return 0;
  if (distance > 10) return 50;
  return 90;
}

// ================= IR SENSOR =================
IRSensor::IRSensor(uint8_t p) {
  pin = p;
}

void IRSensor::begin() {
  pinMode(pin, INPUT);
}

bool IRSensor::isObjectDetected() {
  return digitalRead(pin) == LOW;
}

// ================= SOIL SENSOR =================
SoilSensor::SoilSensor(uint8_t p) {
  pin = p;
}

void SoilSensor::begin() {
  pinMode(pin, INPUT);
}

int SoilSensor::readRaw() {
  return analogRead(pin);
}

String SoilSensor::getMoistureStatus(int value) {
  return (value < 500) ? "WET" : "DRY";
}
