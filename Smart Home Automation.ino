#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

ESP8266WebServer server(80);

int ledPin = D1; // Connect LED or relay

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);

  WiFi.begin(ssid, password);
  Serial.print("Connecting WiFi");
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nWiFi Connected!");

  server.on("/", []() {
    server.send(200, "text/html",
      "<h1>ESP8266 Smart Home</h1>"
      "<p><a href=\"/on\">Turn ON</a></p>"
      "<p><a href=\"/off\">Turn OFF</a></p>");
  });

  server.on("/on", []() { digitalWrite(ledPin, HIGH); server.send(200, "text/html", "<h1>LED ON</h1>"); });
  server.on("/off", []() { digitalWrite(ledPin, LOW); server.send(200, "text/html", "<h1>LED OFF</h1>"); });

  server.begin();
}

void loop() {
  server.handleClient();
}
