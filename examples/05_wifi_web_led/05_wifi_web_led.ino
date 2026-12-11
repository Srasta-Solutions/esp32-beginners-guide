// 05 - Wi-Fi Station Mode and Browser LED Control
// Srasta Solutions - ESP32 Beginner's Guide (MIT License)
//
// Target: ESP32 DevKit (ESP-WROOM-32), arduino-esp32 core 3.x
// Requirements:
//   - 2.4 GHz Wi-Fi network (ESP-WROOM-32 does not support 5 GHz Wi-Fi)
//   - Replace WIFI_SSID and WIFI_PASSWORD below before uploading
//   - Open Serial Monitor at 115200 baud to see the assigned IP address

#include <WiFi.h>
#include <WebServer.h>

const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const int LED_PIN = 2;
bool ledOn = false;

WebServer server(80);

String buildPage() {
  String stateText = ledOn ? "ON" : "OFF";
  String html = "<!DOCTYPE html><html><head><meta name='viewport' content='width=device-width,initial-scale=1'>";
  html += "<title>ESP32 Web LED</title></head><body style='font-family:sans-serif;max-width:420px;margin:40px auto;text-align:center'>";
  html += "<h2>ESP32 LED Control</h2>";
  html += "<p>GPIO 2 LED is currently: <strong>" + stateText + "</strong></p>";
  html += "<p><a href='/on'><button style='padding:12px 24px;margin:6px'>Turn ON</button></a>";
  html += "<a href='/off'><button style='padding:12px 24px;margin:6px'>Turn OFF</button></a></p>";
  html += "</body></html>";
  return html;
}

void handleRoot() {
  server.send(200, "text/html", buildPage());
}

void handleOn() {
  ledOn = true;
  digitalWrite(LED_PIN, HIGH);
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleOff() {
  ledOn = false;
  digitalWrite(LED_PIN, LOW);
  server.sendHeader("Location", "/");
  server.send(303);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to 2.4 GHz Wi-Fi");

  unsigned long startMs = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - startMs < 20000) {
    delay(500);
    Serial.print(".");
  }

  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nConnected!");
    Serial.print("Open http://");
    Serial.print(WiFi.localIP());
    Serial.println(" in your browser.");

    server.on("/", handleRoot);
    server.on("/on", handleOn);
    server.on("/off", handleOff);
    server.begin();
  } else {
    Serial.println("\nWi-Fi connection timed out. Verify 2.4 GHz SSID and password.");
  }
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    server.handleClient();
  }
}
