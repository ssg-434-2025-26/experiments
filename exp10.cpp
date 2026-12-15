// Data Logger with SD Card and DHT11 Sensor

#include <SPI.h>
#include <SD.h>
#include "DHT.h"

#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

const int chipSelect = 4;
const int buttonPin = 3;

File dataFile;
bool sdCardInitialized = false;
unsigned long lastLogTime = 0;
const unsigned long logInterval = 10000; // Log every 10 seconds
bool lastButtonState = HIGH;

void setup() {
  Serial.begin(9600);
  
  // Initialize button with pull-up
  pinMode(buttonPin, INPUT_PULLUP);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Initialize SD card
  Serial.print("Initializing SD card...");
  
  if (!SD.begin(chipSelect)) {
    Serial.println("Card failed, or not present");
    return;
  }
  Serial.println("Card initialized.");
  sdCardInitialized = true;
  
  // Create/Load data file with header
  createDataFile();
  
  Serial.println("Data Logger Ready");
  Serial.println("Auto-logging every 10 seconds");
  Serial.println("Press button for manual log");
  Serial.println("============================");
}

void loop() {
  if (!sdCardInitialized) {
    Serial.println("SD Card not available");
    delay(1000);
    return;
  }
  
  // Automatic logging based on time interval
  if (millis() - lastLogTime >= logInterval) {
    logSensorData("AUTO");
    lastLogTime = millis();
  }
  
  // Manual logging with button press
  bool currentButtonState = digitalRead(buttonPin);
  if (lastButtonState == HIGH && currentButtonState == LOW) {
    logSensorData("MANUAL");
    delay(200); // Simple debounce
  }
  lastButtonState = currentButtonState;
}

void createDataFile() {
  // Check if file exists, if not create it with header
  if (!SD.exists("datalog.csv")) {
    dataFile = SD.open("datalog.csv", FILE_WRITE);
    if (dataFile) {
      dataFile.println("Timestamp,LogType,Temperature(C),Humidity(%),ReadStatus");
      dataFile.close();
      Serial.println("Created new data file with header");
    }
  } else {
    Serial.println("Using existing data file");
  }
}

void logSensorData(String logType) {
  // Read sensor data
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();
  
  String readStatus = "OK";
  
  // Check if any reads failed
  if (isnan(temperature) || isnan(humidity)) {
    readStatus = "FAILED";
    temperature = -999;
    humidity = -999;
  }
  
  // Create data string
  String dataString = createDataString(logType, temperature, humidity, readStatus);
  
  // Write to SD card
  dataFile = SD.open("datalog.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println(dataString);
    dataFile.close();
    
    // Also print to Serial for monitoring
    Serial.println("Logged: " + dataString);
  } else {
    Serial.println("Error opening datalog.csv");
  }
}

String createDataString(String logType, float temp, float hum, String status) {
  String dataString = "";
  
  // Timestamp (millis since start)
  dataString += String(millis());
  dataString += ",";
  
  // Log type
  dataString += logType;
  dataString += ",";
  
  // Temperature
  if (temp == -999) {
    dataString += "NULL";
  } else {
    dataString += String(temp, 1);
  }
  dataString += ",";
  
  // Humidity
  if (hum == -999) {
    dataString += "NULL";
  } else {
    dataString += String(hum, 1);
  }
  dataString += ",";
  
  // Read status
  dataString += status;
  
  return dataString;
}

// Utility function to read and display file contents
void displayFileContents() {
  Serial.println("=== File Contents ===");
  dataFile = SD.open("datalog.csv");
  if (dataFile) {
    while (dataFile.available()) {
      Serial.write(dataFile.read());
    }
    dataFile.close();
  } else {
    Serial.println("Error opening file for reading");
  }
  Serial.println("=====================");
}