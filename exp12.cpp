// Bluetooth Classic Communication with ESP32
// Controls LEDs and reads sensors via Bluetooth SPP

#include "BluetoothSerial.h"
#include "DHT.h"

#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error Bluetooth is not enabled! Please run `make menuconfig` to enable it
#endif

// Bluetooth Serial object
BluetoothSerial SerialBT;

// Sensor setup
#define DHTPIN 5
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// LED pins
const int led1 = 2;
const int led2 = 4;

// Device name
String device_name = "ESP32_Bluetooth";

// Variables
unsigned long lastSensorSend = 0;
bool autoSendEnabled = false;

void setup() {
  Serial.begin(115200);
  
  // Initialize GPIO
  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Initialize Bluetooth
  SerialBT.begin(device_name); // Bluetooth device name
  Serial.printf("Bluetooth device '%s' started.\n", device_name.c_str());
  Serial.println("Pair with your smartphone and open a serial terminal app");
  Serial.println("Available commands:");
  Serial.println("  LED1 ON / LED1 OFF");
  Serial.println("  LED2 ON / LED2 OFF");
  Serial.println("  GET TEMP");
  Serial.println("  GET HUMIDITY");
  Serial.println("  AUTO ON / AUTO OFF");
  Serial.println("  STATUS");
  Serial.println("  HELP");
}

void loop() {
  // Check for incoming Bluetooth data
  if (SerialBT.available()) {
    String message = SerialBT.readString();
    message.trim();
    processCommand(message);
  }
  
  // Auto-send sensor data every 5 seconds if enabled
  if (autoSendEnabled && (millis() - lastSensorSend > 5000)) {
    sendSensorData();
    lastSensorSend = millis();
  }
  
  delay(100);
}

void processCommand(String command) {
  command.toUpperCase();
  Serial.println("Received: " + command);
  
  if (command == "LED1 ON") {
    digitalWrite(led1, HIGH);
    SerialBT.println("LED1 turned ON");
  }
  else if (command == "LED1 OFF") {
    digitalWrite(led1, LOW);
    SerialBT.println("LED1 turned OFF");
  }
  else if (command == "LED2 ON") {
    digitalWrite(led2, HIGH);
    SerialBT.println("LED2 turned ON");
  }
  else if (command == "LED2 OFF") {
    digitalWrite(led2, LOW);
    SerialBT.println("LED2 turned OFF");
  }
  else if (command == "GET TEMP") {
    float temp = dht.readTemperature();
    if (!isnan(temp)) {
      SerialBT.println("Temperature: " + String(temp, 1) + " °C");
    } else {
      SerialBT.println("Error reading temperature");
    }
  }
  else if (command == "GET HUMIDITY") {
    float hum = dht.readHumidity();
    if (!isnan(hum)) {
      SerialBT.println("Humidity: " + String(hum, 1) + " %");
    } else {
      SerialBT.println("Error reading humidity");
    }
  }
  else if (command == "AUTO ON") {
    autoSendEnabled = true;
    SerialBT.println("Auto-send enabled");
  }
  else if (command == "AUTO OFF") {
    autoSendEnabled = false;
    SerialBT.println("Auto-send disabled");
  }
  else if (command == "STATUS") {
    sendStatus();
  }
  else if (command == "HELP") {
    sendHelp();
  }
  else {
    SerialBT.println("Unknown command: " + command);
    SerialBT.println("Type HELP for available commands");
  }
}

void sendSensorData() {
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  
  if (!isnan(temp) && !isnan(hum)) {
    String data = "AUTO: Temp=" + String(temp, 1) + "°C, Hum=" + String(hum, 1) + "%";
    SerialBT.println(data);
  }
}

void sendStatus() {
  String status = "Status: ";
  status += "LED1=" + String(digitalRead(led1) ? "ON" : "OFF");
  status += ", LED2=" + String(digitalRead(led2) ? "ON" : "OFF");
  status += ", AutoSend=" + String(autoSendEnabled ? "ON" : "OFF");
  
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  if (!isnan(temp) && !isnan(hum)) {
    status += ", Temp=" + String(temp, 1) + "°C";
    status += ", Hum=" + String(hum, 1) + "%";
  }
  
  SerialBT.println(status);
}

void sendHelp() {
  SerialBT.println("=== ESP32 Bluetooth Commands ===");
  SerialBT.println("LED1 ON/OFF    - Control LED 1");
  SerialBT.println("LED2 ON/OFF    - Control LED 2");
  SerialBT.println("GET TEMP       - Read temperature");
  SerialBT.println("GET HUMIDITY   - Read humidity");
  SerialBT.println("AUTO ON/OFF    - Enable/disable auto-send");
  SerialBT.println("STATUS         - Get device status");
  SerialBT.println("HELP           - Show this help");
  SerialBT.println("================================");
}