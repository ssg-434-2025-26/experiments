// MQTT Weather Station with ESP32
// Publishes sensor data and accepts remote commands via MQTT

#include <WiFi.h>
#include <PubSubClient.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <Adafruit_BME280.h>

// WiFi credentials
const char* ssid = "Your_WiFi_SSID";
const char* password = "Your_WiFi_Password";

// MQTT Broker settings
const char* mqtt_server = "broker.hivemq.com"; // Public broker
const int mqtt_port = 1883;

// MQTT Topics (make them unique by adding your name/ID)
const char* topic_temp = "esp32/weatherstation/temperature";
const char* topic_humidity = "esp32/weatherstation/humidity";
const char* topic_pressure = "esp32/weatherstation/pressure";
const char* topic_led = "esp32/weatherstation/led";
const char* topic_status = "esp32/weatherstation/status";
const char* topic_config = "esp32/weatherstation/config";

// Sensor and LED
Adafruit_BME280 bme;
const int ledPin = 2;

// Timing variables
unsigned long lastMsg = 0;
const long interval = 10000; // Publish every 10 seconds
int publishInterval = 10000;

// WiFi and MQTT clients
WiFiClient espClient;
PubSubClient client(espClient);

void setup() {
  Serial.begin(115200);
  
  // Initialize LED
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  // Initialize BME280 sensor
  if (!bme.begin(0x76)) { // 0x76 is common I2C address
    Serial.println("Could not find a valid BME280 sensor, check wiring!");
    while (1);
  }
  
  setup_wifi();
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}

void setup_wifi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("]: ");
  
  String message;
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  Serial.println(message);

  // Handle LED control topic
  if (String(topic) == topic_led) {
    if (message == "ON") {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED turned ON via MQTT");
      client.publish(topic_status, "LED turned ON");
    } else if (message == "OFF") {
      digitalWrite(ledPin, LOW);
      Serial.println("LED turned OFF via MQTT");
      client.publish(topic_status, "LED turned OFF");
    }
  }
  
  // Handle configuration topic
  if (String(topic) == topic_config) {
    if (message.startsWith("INTERVAL")) {
      int newInterval = message.substring(9).toInt();
      if (newInterval >= 5000 && newInterval <= 60000) {
        publishInterval = newInterval;
        Serial.println("Publish interval set to: " + String(publishInterval) + "ms");
        client.publish(topic_status, "Interval set to " + String(publishInterval));
      }
    }
  }
}

void reconnect() {
  // Loop until we're reconnected
  while (!client.connected()) {
    Serial.print("Attempting MQTT connection...");
    
    // Create a random client ID
    String clientId = "ESP32WeatherStation-";
    clientId += String(random(0xffff), HEX);
    
    // Attempt to connect
    if (client.connect(clientId.c_str())) {
      Serial.println("connected");
      
      // Subscribe to topics
      client.subscribe(topic_led);
      client.subscribe(topic_config);
      
      // Publish connection status
      client.publish(topic_status, "Weather station connected");
      
    } else {
      Serial.print("failed, rc=");
      Serial.print(client.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > publishInterval) {
    lastMsg = now;
    
    // Read sensor data
    float temperature = bme.readTemperature();
    float humidity = bme.readHumidity();
    float pressure = bme.readPressure() / 100.0F; // Convert to hPa
    
    // Check if any reads failed
    if (isnan(temperature) || isnan(humidity) || isnan(pressure)) {
      Serial.println("Failed to read from BME280 sensor!");
      client.publish(topic_status, "Sensor read error");
      return;
    }
    
    // Publish sensor data
    char tempString[8];
    dtostrf(temperature, 1, 2, tempString);
    client.publish(topic_temp, tempString);
    
    char humidString[8];
    dtostrf(humidity, 1, 2, humidString);
    client.publish(topic_humidity, humidString);
    
    char pressureString[8];
    dtostrf(pressure, 1, 2, pressureString);
    client.publish(topic_pressure, pressureString);
    
    // Print to serial for debugging
    Serial.print("Temperature: ");
    Serial.print(tempString);
    Serial.println(" °C");
    
    Serial.print("Humidity: ");
    Serial.print(humidString);
    Serial.println(" %");
    
    Serial.print("Pressure: ");
    Serial.print(pressureString);
    Serial.println(" hPa");
    
    Serial.println("---");
  }
}

// Utility function to publish device info
void publishDeviceInfo() {
  client.publish(topic_status, "ESP32 Weather Station Online");
  client.publish(topic_status, "IP: " + WiFi.localIP().toString());
  client.publish(topic_status, "RSSI: " + String(WiFi.RSSI()) + " dBm");
}