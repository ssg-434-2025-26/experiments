// Analog Input & PWM Output
// Controls LED brightness (PWM) based on potentiometer position (ADC)

const int potPin = A0;   // Potentiometer connected to analog pin A0
const int ledPin = 9;    // LED connected to digital pin 9 (PWM capable)

int potValue = 0;        // value read from the potentiometer
int pwmValue = 0;        // value output to the PWM (analog out)

void setup() {
  Serial.begin(9600);    // initialize serial communication
  pinMode(ledPin, OUTPUT); // declare the ledPin as an OUTPUT
}

void loop() {
  potValue = analogRead(potPin);                  // read the pot value (0-1023)
  pwmValue = map(potValue, 0, 1023, 0, 255);     // scale it to the range for analogWrite (0-255)
  analogWrite(ledPin, pwmValue);                  // set the LED brightness with the scaled value

  // Print values to Serial Monitor for debugging
  Serial.print("Potentiometer = ");
  Serial.print(potValue);
  Serial.print("\t PWM Value = ");
  Serial.println(pwmValue);

  delay(10);        // short delay for stability
}