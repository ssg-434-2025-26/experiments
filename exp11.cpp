// Wi-Fi Web Server with ESP32
// Controls LEDs and displays sensor data via web interface

#include <WiFi.h>
#include <WebServer.h>
#include "DHT.h"

// WiFi credentials
const char* ssid = "ESP32_WebServer";
const char* password = "12345678";

// Sensor setup
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// LED pins
const int led1 = 26;
const int led2 = 27;

// Web server on port 80
WebServer server(80);

// Variables for sensor data
float temperature = 0;
float humidity = 0;
unsigned long lastSensorRead = 0;

void setup() {
  Serial.begin(115200);
  
  // Initialize GPIO
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Start Access Point
  WiFi.softAP(ssid, password);
  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);
  
  // Define server routes
  server.on("/", handleRoot);
  server.on("/led1on", handleLed1On);
  server.on("/led1off", handleLed1Off);
  server.on("/led2on", handleLed2On);
  server.on("/led2off", handleLed2Off);
  server.on("/data", handleData);
  server.onNotFound(handleNotFound);
  
  // Start server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
  
  // Read sensor every 2 seconds
  if (millis() - lastSensorRead > 2000) {
    readSensorData();
    lastSensorRead = millis();
  }
}

void readSensorData() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  if (!isnan(h) && !isnan(t)) {
    humidity = h;
    temperature = t;
  }
}

void handleRoot() {
  String html = R"=====(
<!DOCTYPE html>
<html>
<head>
  <title>ESP32 Web Server</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial; margin: 40px; background: #f0f0f0; }
    .container { max-width: 800px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; }
    .button { padding: 10px 20px; margin: 5px; border: none; border-radius: 5px; cursor: pointer; font-size: 16px; }
    .on { background: #4CAF50; color: white; }
    .off { background: #f44336; color: white; }
    .sensor { background: #2196F3; color: white; padding: 15px; margin: 10px 0; border-radius: 5px; }
    .auto-refresh { background: #FF9800; color: white; padding: 10px; margin: 10px 0; }
  </style>
  <script>
    function updateSensorData() {
      fetch('/data')
        .then(response => response.json())
        .then(data => {
          document.getElementById('temperature').innerText = data.temperature.toFixed(1);
          document.getElementById('humidity').innerText = data.humidity.toFixed(1);
          document.getElementById('led1Status').innerText = data.led1 ? 'ON' : 'OFF';
          document.getElementById('led2Status').innerText = data.led2 ? 'ON' : 'OFF';
        });
    }
    
    // Update sensor data every 3 seconds
    setInterval(updateSensorData, 3000);
    
    // Initial update
    window.onload = updateSensorData;
  </script>
</head>
<body>
  <div class="container">
    <h1>ESP32 Web Server Control Panel</h1>
    
    <div class="sensor">
      <h2>Sensor Data</h2>
      <p>Temperature: <span id="temperature">--</span> °C</p>
      <p>Humidity: <span id="humidity">--</span> %</p>
    </div>
    
    <div class="auto-refresh">
      <p>Data auto-updates every 3 seconds</p>
    </div>
    
    <h2>LED Control</h2>
    <p>LED 1 Status: <span id="led1Status">--</span></p>
    <button class="button on" onclick="location.href='/led1on'">LED 1 ON</button>
    <button class="button off" onclick="location.href='/led1off'">LED 1 OFF</button>
    
    <p>LED 2 Status: <span id="led2Status">--</span></p>
    <button class="button on" onclick="location.href='/led2on'">LED 2 ON</button>
    <button class="button off" onclick="location.href='/led2off'">LED 2 OFF</button>
    
    <div style="margin-top: 20px;">
      <button class="button" style="background: #9C27B0;" onclick="updateSensorData()">Manual Refresh</button>
    </div>
  </div>
</body>
</html>
)=====";
  
  server.send(200, "text/html", html);
}

void handleLed1On() {
  digitalWrite(led1, HIGH);
  server.send(200, "text/plain", "LED1 ON");
}

void handleLed1Off() {
  digitalWrite(led1, LOW);
  server.send(200, "text/plain", "LED1 OFF");
}

void handleLed2On() {
  digitalWrite(led2, HIGH);
  server.send(200, "text/plain", "LED2 ON");
}

void handleLed2Off() {
  digitalWrite(led2, LOW);
  server.send(200, "text/plain", "LED2 OFF");
}

void handleData() {
  String json = "{";
  json += "\"temperature\":" + String(temperature) + ",";
  json += "\"humidity\":" + String(humidity) + ",";
  json += "\"led1\":" + String(digitalRead(led1)) + ",";
  json += "\"led2\":" + String(digitalRead(led2));
  json += "}";
  
  server.send(200, "application/json", json);
}

void handleNotFound() {
  server.send(404, "text/plain", "Page Not Found");
}