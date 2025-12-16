#include <WiFi.h>
#include <HTTPClient.h>
#include <WebServer.h>

// ================= WIFI =================
const char* ssid = "____";
const char* password = "4Ginternet";

// ================= BACKEND API =================
const char* BACKEND_URL = "http://192.168.254.110:5000/api/add";

// ================= ESP32 SERVER =================
WebServer server(8080);

// ================= GLOBAL DATA =================
String latestPayload = "";
bool newDataAvailable = false;   // ✅ IMPORTANT FLAG

// ================= SETUP =================
void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }

  Serial.println("\nESP32 CONNECTED");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());

  server.on("/update", HTTP_POST, handleUpdate);
  server.begin();

  Serial.println("ESP32 Gateway Ready");
}

// ================= LOOP =================
void loop() {
  server.handleClient();

  // SEND ONLY IF NEW DATA ARRIVED
  if (newDataAvailable) {
    sendToBackend(latestPayload);
    newDataAvailable = false;  // 🔒 RESET
  }
}

// ================= RECEIVE FROM ESP8266 =================
void handleUpdate() {
  latestPayload = server.arg("plain");
  newDataAvailable = true;     // ✅ MARK AS NEW

  Serial.println("RECEIVED JSON:");
  Serial.println(latestPayload);

  server.send(200, "application/json", "{\"status\":\"ok\"}");
}

// ================= SEND TO BACKEND =================
void sendToBackend(String payload) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi not connected");
    return;
  }

  HTTPClient http;
  http.begin(BACKEND_URL);
  http.addHeader("Content-Type", "application/json");

  int code = http.POST(payload);
  String response = http.getString();

  http.end();

  Serial.print("Sent to backend, code: ");
  Serial.println(code);
  Serial.print("Backend response: ");
  Serial.println(response);
}
