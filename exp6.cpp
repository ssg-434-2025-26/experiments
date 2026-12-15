// Servo Motor Control with Potentiometer
// Controls the angle of a servo motor using a potentiometer.

#include <Servo.h>

Servo myServo;  // Create a servo object to control a servo

const int potPin = A0; // Potentiometer connected to analog pin A0
const int servoPin = 9; // Servo signal pin connected to digital pin 9

int potValue;    // value read from the potentiometer
int angle;       // angle to set the servo to

void setup() {
  myServo.attach(servoPin); // Attaches the servo on pin 9 to the servo object
  Serial.begin(9600);
}

void loop() {
  // Part A: Basic Sweep (Comment out Part B code to test this)
  // basicSweep();

  // Part B: Potentiometer Control (Comment out Part A code to test this)
  potentiometerControl();
}

void basicSweep() {
  for (angle = 0; angle <= 180; angle += 1) { // goes from 0 degrees to 180 degrees
    myServo.write(angle);                     // tell servo to go to position in variable 'angle'
    delay(15);                                // waits 15ms for the servo to reach the position
  }
  for (angle = 180; angle >= 0; angle -= 1) { // goes from 180 degrees to 0 degrees
    myServo.write(angle);
    delay(15);
  }
}

void potentiometerControl() {
  potValue = analogRead(potPin);            // reads the value of the potentiometer (value between 0 and 1023)
  angle = map(potValue, 0, 1023, 0, 180);   // scale it to use it with the servo (value between 0 and 180 degrees)
  myServo.write(angle);                      // sets the servo position according to the scaled value

  // Print values to Serial Monitor
  Serial.print("Potentiometer: ");
  Serial.print(potValue);
  Serial.print("\t Servo Angle: ");
  Serial.println(angle);

  delay(15);                                 // short delay for stability and to avoid jitter
}