// Serial Communication & PC Interface
// Controls an LED via commands from the Serial Monitor.

const int ledPin = 9;
String inputString = "";      // a String to hold incoming data
bool stringComplete = false;  // whether the string is complete

void setup() {
  pinMode(ledPin, OUTPUT);
  Serial.begin(9600);         // initialize serial at 9600 baud
  while (!Serial) { ; }       // wait for serial port to connect (needed for native USB)
  Serial.println("Arduino Ready. Send commands: ON, OFF, or BLINK");
}

void loop() {
  // Simulate sending sensor data to PC
  int sensorValue = analogRead(A0);
  Serial.print("Sensor: ");
  Serial.println(sensorValue);

  // Check for incoming commands from PC
  if (stringComplete) {
    inputString.trim(); // Remove any whitespace or newline characters

    if (inputString == "ON") {
      digitalWrite(ledPin, HIGH);
      Serial.println("LED turned ON.");
    } else if (inputString == "OFF") {
      digitalWrite(ledPin, LOW);
      Serial.println("LED turned OFF.");
    } else if (inputString == "BLINK") {
      Serial.println("Blinking LED...");
      for (int i = 0; i < 6; i++) { // Blink 3 times (6 state changes)
        digitalWrite(ledPin, !digitalRead(ledPin));
        delay(250);
      }
    } else {
      Serial.println("Unknown command. Use ON, OFF, or BLINK.");
    }

    // Clear the string for the next command
    inputString = "";
    stringComplete = false;
  }
  delay(500); // Slow down the sensor data output
}

void serialEvent() {
  while (Serial.available()) {
    // Get the new byte of data
    char inChar = (char)Serial.read();
    // Add it to the inputString if it's not a newline or carriage return
    if (inChar != '\n' && inChar != '\r') {
      inputString += inChar;
    }
    // If a newline character is received, set a flag so the main loop can process it
    if (inChar == '\n') {
      stringComplete = true;
    }
  }
}