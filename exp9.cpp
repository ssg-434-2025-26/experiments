// Real-Time Clock System with DS3231
// Implements time display and event logging

#include <Wire.h>
#include "RTClib.h"
#include <LiquidCrystal_I2C.h>

// Initialize RTC and LCD objects
RTC_DS3231 rtc;
LiquidCrystal_I2C lcd(0x27, 16, 2); // Adjust I2C address if needed

// Button pins
const int button1 = 2;
const int button2 = 3;

// Event tracking
String lastEvent = "No events";
DateTime eventTime;

void setup() {
  Serial.begin(9600);
  
  // Initialize buttons with internal pull-up resistors
  pinMode(button1, INPUT_PULLUP);
  pinMode(button2, INPUT_PULLUP);
  
  // Initialize RTC
  if (!rtc.begin()) {
    Serial.println("Couldn't find RTC");
    while (1);
  }
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("RTC System");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  delay(2000);
  
  // Check if RTC lost power and set time if needed
  if (rtc.lostPower()) {
    Serial.println("RTC lost power, setting time!");
    // This line sets the RTC to the date & time this sketch was compiled
    rtc.adjust(DateTime(F(__DATE__), F(__TIME__)));
  }
  
  // Uncomment line below to set RTC to a specific date/time
  // rtc.adjust(DateTime(2024, 1, 21, 16, 30, 0));
  
  lcd.clear();
  Serial.println("RTC System Ready");
}

void loop() {
  static unsigned long lastDisplayUpdate = 0;
  static unsigned long lastButtonCheck = 0;
  
  // Update display every 500ms
  if (millis() - lastDisplayUpdate >= 500) {
    updateDisplay();
    lastDisplayUpdate = millis();
  }
  
  // Check buttons every 100ms
  if (millis() - lastButtonCheck >= 100) {
    checkButtons();
    lastButtonCheck = millis();
  }
}

void updateDisplay() {
  DateTime now = rtc.now();
  
  // Display current time on first row
  lcd.setCursor(0, 0);
  lcd.print("Time: ");
  print2Digits(lcd, now.hour());
  lcd.print(':');
  print2Digits(lcd, now.minute());
  lcd.print(':');
  print2Digits(lcd, now.second());
  lcd.print("   "); // Clear any leftover characters
  
  // Display last event on second row
  lcd.setCursor(0, 1);
  lcd.print(lastEvent);
  
  // Also print to Serial for monitoring
  Serial.print("Current Time: ");
  print2Digits(Serial, now.hour());
  Serial.print(':');
  print2Digits(Serial, now.minute());
  Serial.print(':');
  print2Digits(Serial, now.second());
  Serial.print(" | ");
  Serial.println(lastEvent);
}

void checkButtons() {
  static bool lastButton1State = HIGH;
  static bool lastButton2State = HIGH;
  
  bool currentButton1State = digitalRead(button1);
  bool currentButton2State = digitalRead(button2);
  
  // Check for button1 press (falling edge)
  if (lastButton1State == HIGH && currentButton1State == LOW) {
    logEvent("Event 1: Button A");
  }
  
  // Check for button2 press (falling edge)
  if (lastButton2State == HIGH && currentButton2State == LOW) {
    logEvent("Event 2: Button B");
  }
  
  lastButton1State = currentButton1State;
  lastButton2State = currentButton2State;
}

void logEvent(String event) {
  eventTime = rtc.now();
  lastEvent = event;
  
  // Format: "A 14:30:25" or "B 14:30:26"
  String displayEvent = event.substring(7, 8) + " ";
  print2Digits(displayEvent, eventTime.hour());
  displayEvent += ':';
  print2Digits(displayEvent, eventTime.minute());
  displayEvent += ':';
  print2Digits(displayEvent, eventTime.second());
  
  lastEvent = displayEvent;
  
  // Print detailed event to Serial
  Serial.print("*** EVENT LOGGED: ");
  Serial.print(event);
  Serial.print(" at ");
  Serial.print(eventTime.year(), DEC);
  Serial.print('/');
  Serial.print(eventTime.month(), DEC);
  Serial.print('/');
  Serial.print(eventTime.day(), DEC);
  Serial.print(' ');
  Serial.print(eventTime.hour(), DEC);
  Serial.print(':');
  Serial.print(eventTime.minute(), DEC);
  Serial.print(':');
  Serial.print(eventTime.second(), DEC);
  Serial.println(" ***");
}

// Helper function to print 2 digits with leading zero
void print2Digits(LiquidCrystal_I2C &lcd, int number) {
  if (number < 10) {
    lcd.print('0');
  }
  lcd.print(number);
}

void print2Digits(HardwareSerial &serial, int number) {
  if (number < 10) {
    serial.print('0');
  }
  serial.print(number);
}

void print2Digits(String &str, int number) {
  if (number < 10) {
    str += '0';
  }
  str += String(number);
}