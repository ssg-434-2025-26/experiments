// Temperature Monitoring System with I2C LCD and DHT11

#include <DHT.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Define DHT Sensor Parameters
#define DHTPIN 2
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// Set the LCD I2C address and dimensions (0x27 is a common default, use I2C scanner to find yours)
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Alert LED
const int alertLedPin = 9;
float temperatureThreshold = 25.0; // Set your threshold temperature here

void setup() {
  Serial.begin(9600);
  pinMode(alertLedPin, OUTPUT);

  // Initialize DHT sensor
  dht.begin();

  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("Initializing...");
  delay(2000);
  lcd.clear();
}

void loop() {
  delay(2000); // Wait a few seconds between measurements. DHT11 is slow.

  float humidity = dht.readHumidity();
  float temperature = dht.readTemperature(); // Read temperature as Celsius

  // Check if any reads failed and exit early (to try again).
  if (isnan(humidity) || isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    lcd.setCursor(0, 0);
    lcd.print("Sensor Error!   ");
    return;
  }

  // Print to Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(humidity);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" *C ");

  // Display on LCD
  lcd.setCursor(0, 0); // First row
  lcd.print("Temp: ");
  lcd.print(temperature, 1); // Display with 1 decimal place
  lcd.print((char)223); // Degree symbol
  lcd.print("C ");
  
  lcd.setCursor(0, 1); // Second row
  lcd.print("Humidity: ");
  lcd.print(humidity, 0); // Display with 0 decimal places
  lcd.print("% ");

  // Check temperature threshold
  if (temperature > temperatureThreshold) {
    digitalWrite(alertLedPin, HIGH);
    lcd.setCursor(12, 0); // Blink "HOT" on the display
    lcd.print("HOT");
  } else {
    digitalWrite(alertLedPin, LOW);
    lcd.setCursor(12, 0);
    lcd.print("   "); // Clear the "HOT" message
  }
}