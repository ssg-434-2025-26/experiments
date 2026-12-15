
// Part A: Basic Blink
// C++
// Basic Blink - Part A
// This code blinks an LED connected to Pin 13.

void setup() {
  pinMode(13, OUTPUT); // Initialize digital pin 13 as an output.
}

void loop() {
  digitalWrite(13, HIGH); // Turn the LED on (HIGH is the voltage level)
  delay(1000);            // Wait for a second
  digitalWrite(13, LOW);  // Turn the LED off by making the voltage LOW
  delay(1000);            // Wait for a second
}


//Part B: Button State Reading
//C++
// Button State Reading - Part B
// This code reads a button on Pin 2 and turns on the built-in LED (Pin 13) when pressed.

const int buttonPin = 2;  // the number of the pushbutton pin
const int ledPin = 13;    // the number of the LED pin

int buttonState = 0;      // variable for reading the pushbutton status

void setup() {
  pinMode(ledPin, OUTPUT);      // initialize the LED pin as an output
  pinMode(buttonPin, INPUT);    // initialize the pushbutton pin as an input
  Serial.begin(9600);           // initialize serial communication at 9600 bps
}

void loop() {
  buttonState = digitalRead(buttonPin); // read the state of the pushbutton value

  if (buttonState == LOW) {             // check if the button is pressed (LOW due to pull-up)
    digitalWrite(ledPin, HIGH);         // turn LED on
    Serial.println("Button pressed!");  // print message to serial monitor
  } else {
    digitalWrite(ledPin, LOW);          // turn LED off
  }
  delay(10); // Short delay for stability
}


//Part C: Toggle with Debouncing
//C++
// Toggle Control with Debouncing - Part C
// Each press of the button toggles the LED state.

const int buttonPin = 2;
const int ledPin = 13;

int ledState = HIGH;         // current state of the LED
int buttonState;             // current reading from the input pin
int lastButtonState = HIGH;  // previous reading from the input pin

unsigned long lastDebounceTime = 0;  // the last time the output pin was toggled
unsigned long debounceDelay = 50;    // the debounce time; increase if unstable

void setup() {
  pinMode(buttonPin, INPUT);
  pinMode(ledPin, OUTPUT);
  digitalWrite(ledPin, ledState); // set initial LED state
}

void loop() {
  int reading = digitalRead(buttonPin); // read the button state

  // Check if the button state changed (due to noise or pressing)
  if (reading != lastButtonState) {
    lastDebounceTime = millis(); // reset the debouncing timer
  }

  // If the reading has been stable for longer than the debounce delay
  if ((millis() - lastDebounceTime) > debounceDelay) {
    // if the button state has changed:
    if (reading != buttonState) {
      buttonState = reading;

      // only toggle the LED if the new button state is LOW (pressed)
      if (buttonState == LOW) {
        ledState = !ledState; // toggle the LED state
        digitalWrite(ledPin, ledState);
      }
    }
  }
  lastButtonState = reading; // save the reading for the next loop iteration
}