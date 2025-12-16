#ifndef SENSORS_H
#define SENSORS_H

#include <Arduino.h>

// ================= ULTRASONIC SENSOR =================
class UltrasonicSensor {
private:
  uint8_t trigPin;
  uint8_t echoPin;

public:
  UltrasonicSensor(uint8_t trig, uint8_t echo);
  void begin();
  long getDistanceCM();
  int getFillLevel(long distance);
};

// ================= IR SENSOR =================
class IRSensor {
private:
  uint8_t pin;

public:
  IRSensor(uint8_t p);
  void begin();
  bool isObjectDetected();
};

// ================= SOIL MOISTURE SENSOR =================
class SoilSensor {
private:
  uint8_t pin;

public:
  SoilSensor(uint8_t p);
  void begin();
  int readRaw();
  String getMoistureStatus(int value);
};

#endif
