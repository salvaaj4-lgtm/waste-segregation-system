#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <Servo.h>
#include "Sensors.h"

// ================= WIFI =================
const char* ssid = "____";
const char* password = "4Ginternet";

// ================= ESP32 ENDPOINT =================
const char* esp32EndpointData = "http://192.168.254.132:8080/update";

// ================= SENSORS =================
UltrasonicSensor ultrasonic(D1, D2);
IRSensor irSensor(D5);
SoilSensor soilSensor(A0);

// ================= SERVO =================
Servo sorterServo;
const int servoPin = D4;
const int neutralAngle = 90;
const int wetAngle = 180;
const int dryAngle = 0;

// ================= MODES =================
enum Mode { AUTO, MAINTENANCE, SLEEP };
Mode currentMode = AUTO;

// ================= FLAGS =================
volatile bool irTriggered = false;
unsigned long lastIRTime = 0;
const unsigned long debounceIR = 500;

// ================= BUTTON =================
const int modeButtonPin = D6;
volatile bool buttonPressed = false;
unsigned long lastButtonTime = 0;
const unsigned long debounceButton = 300;

// ================= ISR =================
ICACHE_RAM_ATTR void IR_ISR() {
  unsigned long now = millis();
  if (now - lastIRTime > debounceIR) {
    irTriggered = true;
    lastIRTime = now;
  }
}

ICACHE_RAM_ATTR void buttonISR() {
  unsigned long now = millis();
  if (now - lastButtonTime > debounceButton) {
    buttonPressed = true;
    lastButtonTime = now;
  }
}

// ================= UTIL =================
const char* modeToString(Mode m) {
  switch (m) {
    case AUTO: return "AUTO";
    case MAINTENANCE: return "MAINTENANCE";
    case SLEEP: return "SLEEP";
    default: return "UNKNOWN";
  }
}

void setup() {
  Serial.begin(9600);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nESP8266 Connected");

  ultrasonic.begin();
  irSensor.begin();
  soilSensor.begin();

  sorterServo.attach(servoPin);
  sorterServo.write(neutralAngle);

  // Button interrupt
  pinMode(modeButtonPin, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(modeButtonPin), buttonISR, FALLING);

  // IR interrupt
  pinMode(D5, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(D5), IR_ISR, FALLING);

  Serial.print("Starting in mode: ");
  Serial.println(modeToString(currentMode));
}

void loop() {
  // ===== BUTTON MODE SWITCH =====
  if (buttonPressed) {
    buttonPressed = false;
    switch (currentMode) {
      case AUTO: currentMode = MAINTENANCE; break;
      case MAINTENANCE: currentMode = SLEEP; break;
      case SLEEP: currentMode = AUTO; break;
    }
    Serial.print("Mode changed to: ");
    Serial.println(modeToString(currentMode));
  }

  // ===== IR SENSOR TRIGGER =====
  if (irTriggered) {
    irTriggered = false;

    // Skip sensor actions if in MAINTENANCE
    if (currentMode == MAINTENANCE) return;

    Serial.println("IR detected, waiting 2 seconds for moisture reading...");
    delay(2000); // ⏳ moisture sensor

    long distance = ultrasonic.getDistanceCM();
    int fill = ultrasonic.getFillLevel(distance);
    int soilRaw = soilSensor.readRaw();
    String soil = soilSensor.getMoistureStatus(soilRaw);

    Serial.print("Mode: ");
    Serial.println(modeToString(currentMode));
    Serial.print("Distance: "); Serial.println(distance);
    Serial.print("Soil: "); Serial.println(soil);

    // Servo action (AUTO + SLEEP)
    int targetAngle = (soil == "WET") ? wetAngle : dryAngle;
    sorterServo.write(targetAngle);
    delay(800);
    sorterServo.write(neutralAngle);

    // Send data only in AUTO
    if (currentMode == AUTO) {
      sendSensorData(fill, soil);
    }
  }
}

void sendSensorData(int distance, String soil) {
  if (WiFi.status() != WL_CONNECTED) return;

  WiFiClient client;
  HTTPClient http;

  http.begin(client, esp32EndpointData);
  http.addHeader("Content-Type", "application/json");

  String json = "{\"distance\":" + String(distance) +
                ",\"ir\":1,\"moisture\":\"" + soil + "\"}";

  int code = http.POST(json);
  Serial.print("POST to ESP32: ");
  Serial.println(code);

  http.end();
}
