// BLE Service Implementation with ESP32
// Creates custom BLE services for sensor data and control

#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEServer.h>
#include <BLE2902.h>
#include "DHT.h"

// Sensor setup
#define DHTPIN 4
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// LED pin
const int ledPin = 2;

// BLE Definitions
#define SERVICE_UUID        "4fafc201-1fb5-459e-8fcc-c5c9c331914b"
#define CHARACTERISTIC_UUID_TEMP "beb5483e-36e1-4688-b7f5-ea07361b26a8"
#define CHARACTERISTIC_UUID_HUMID "beb5483e-36e1-4688-b7f5-ea07361b26a9"
#define CHARACTERISTIC_UUID_LED   "beb5483e-36e1-4688-b7f5-ea07361b26aa"
#define CHARACTERISTIC_UUID_CONFIG "beb5483e-36e1-4688-b7f5-ea07361b26ab"

// BLE Objects
BLEServer* pServer = NULL;
BLECharacteristic* pTempCharacteristic = NULL;
BLECharacteristic* pHumidCharacteristic = NULL;
BLECharacteristic* pLedCharacteristic = NULL;
BLECharacteristic* pConfigCharacteristic = NULL;

bool deviceConnected = false;
bool oldDeviceConnected = false;
bool notifyEnabled = false;
uint32_t notifyInterval = 5000; // Default 5 seconds

// Sensor data
float temperature = 0;
float humidity = 0;
unsigned long lastNotifyTime = 0;

class MyServerCallbacks: public BLEServerCallbacks {
    void onConnect(BLEServer* pServer) {
      deviceConnected = true;
      Serial.println("Device connected");
    };

    void onDisconnect(BLEServer* pServer) {
      deviceConnected = false;
      Serial.println("Device disconnected");
    }
};

class LedCallback: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string value = pCharacteristic->getValue();
      
      if (value.length() > 0) {
        String command = String(value.c_str());
        command.toUpperCase();
        
        if (command == "ON") {
          digitalWrite(ledPin, HIGH);
          Serial.println("LED turned ON via BLE");
          pLedCharacteristic->setValue("ON");
        } else if (command == "OFF") {
          digitalWrite(ledPin, LOW);
          Serial.println("LED turned OFF via BLE");
          pLedCharacteristic->setValue("OFF");
        } else {
          pLedCharacteristic->setValue("UNKNOWN");
        }
        
        pLedCharacteristic->notify();
      }
    }
};

class ConfigCallback: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) {
      std::string value = pCharacteristic->getValue();
      
      if (value.length() > 0) {
        String config = String(value.c_str());
        
        if (config == "NOTIFY ON") {
          notifyEnabled = true;
          pConfigCharacteristic->setValue("NOTIFY ENABLED");
          Serial.println("Notifications enabled");
        } else if (config == "NOTIFY OFF") {
          notifyEnabled = false;
          pConfigCharacteristic->setValue("NOTIFY DISABLED");
          Serial.println("Notifications disabled");
        } else if (config.startsWith("INTERVAL")) {
          int interval = config.substring(9).toInt();
          if (interval >= 1000 && interval <= 60000) {
            notifyInterval = interval;
            pConfigCharacteristic->setValue("INTERVAL SET: " + String(interval));
            Serial.println("Notify interval set to: " + String(interval) + "ms");
          }
        } else {
          pConfigCharacteristic->setValue("UNKNOWN COMMAND");
        }
        
        pConfigCharacteristic->notify();
      }
    }
};

void setup() {
  Serial.begin(115200);
  
  // Initialize GPIO
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, LOW);
  
  // Initialize DHT sensor
  dht.begin();
  
  // Create BLE device
  BLEDevice::init("ESP32_Sensor_Node");
  
  // Create BLE Server
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(new MyServerCallbacks());
  
  // Create BLE Service
  BLEService *pService = pServer->createService(SERVICE_UUID);
  
  // Create Temperature Characteristic
  pTempCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID_TEMP,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  pTempCharacteristic->addDescriptor(new BLE2902());
  
  // Create Humidity Characteristic
  pHumidCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID_HUMID,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  pHumidCharacteristic->addDescriptor(new BLE2902());
  
  // Create LED Control Characteristic
  pLedCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID_LED,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_WRITE |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  pLedCharacteristic->setCallbacks(new LedCallback());
  pLedCharacteristic->setValue("OFF");
  
  // Create Configuration Characteristic
  pConfigCharacteristic = pService->createCharacteristic(
                      CHARACTERISTIC_UUID_CONFIG,
                      BLECharacteristic::PROPERTY_READ |
                      BLECharacteristic::PROPERTY_WRITE |
                      BLECharacteristic::PROPERTY_NOTIFY
                    );
  pConfigCharacteristic->setCallbacks(new ConfigCallback());
  pConfigCharacteristic->setValue("READY");
  
  // Start the service
  pService->start();
  
  // Start advertising
  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(true);
  pAdvertising->setMinPreferred(0x06);  // functions that help with iPhone connections issue
  pAdvertising->setMinPreferred(0x12);
  BLEDevice::startAdvertising();
  
  Serial.println("BLE Sensor Node Ready");
  Serial.println("Device Name: ESP32_Sensor_Node");
  Serial.println("Service UUID: " + String(SERVICE_UUID));
  Serial.println("Connect with a BLE scanner app to interact");
}

void loop() {
  // Read sensor data
  readSensorData();
  
  // Handle BLE connection status
  if (!deviceConnected && oldDeviceConnected) {
    delay(500); // give the bluetooth stack the chance to get things ready
    pServer->startAdvertising(); // restart advertising
    Serial.println("Start advertising");
    oldDeviceConnected = deviceConnected;
  }
  
  if (deviceConnected && !oldDeviceConnected) {
    oldDeviceConnected = deviceConnected;
  }
  
  // Send notifications if enabled and connected
  if (deviceConnected && notifyEnabled) {
    if (millis() - lastNotifyTime > notifyInterval) {
      sendSensorNotifications();
      lastNotifyTime = millis();
    }
  }
  
  delay(1000);
}

void readSensorData() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  
  if (!isnan(t) && !isnan(h)) {
    temperature = t;
    humidity = h;
  }
}

void sendSensorNotifications() {
  // Update temperature characteristic
  String tempStr = String(temperature, 1);
  pTempCharacteristic->setValue(tempStr.c_str());
  pTempCharacteristic->notify();
  
  // Update humidity characteristic
  String humidStr = String(humidity, 1);
  pHumidCharacteristic->setValue(humidStr.c_str());
  pHumidCharacteristic->notify();
  
  Serial.println("Sent sensor data via BLE: " + tempStr + "°C, " + humidStr + "%");
}