// DC Motor Control using L298N Driver
// Controls speed and direction of a single DC motor.

// Motor A connections
const int enA = 9; // Enable Pin (PWM)
const int in1 = 4;
const int in2 = 5;

// Potentiometer connection
const int potPin = A0;

void setup() {
  // Set all the motor control pins to outputs
  pinMode(enA, OUTPUT);
  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  
  // Initially turn off motor - Coasting stop
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);

  Serial.begin(9600);
}

void loop() {
  // Part A: Simple Speed Ramp (Comment out Part B to test this)
  // directionControl();
  // delay(1000);

  // Part B: Potentiometer Control (Comment out Part A to test this)
  potentiometerControl();
}

void directionControl() {
  // This function ramps the speed up and down in one direction, then the other.

  // Set motor to clockwise direction
  digitalWrite(in1, HIGH);
  digitalWrite(in2, LOW);

  // Accelerate from 0 to maximum speed
  for (int i = 0; i < 256; i++) {
    analogWrite(enA, i);
    delay(20);
  }
  // Decelerate from maximum speed to 0
  for (int i = 255; i >= 0; --i) {
    analogWrite(enA, i);
    delay(20);
  }

  // Change motor direction to counter-clockwise
  digitalWrite(in1, LOW);
  digitalWrite(in2, HIGH);

  // Accelerate from 0 to maximum speed
  for (int i = 0; i < 256; i++) {
    analogWrite(enA, i);
    delay(20);
  }
  // Decelerate from maximum speed to 0
  for (int i = 255; i >= 0; --i) {
    analogWrite(enA, i);
    delay(20);
  }

  // Turn off motor
  digitalWrite(in1, LOW);
  digitalWrite(in2, LOW);
  delay(1000);
}

void potentiometerControl() {
  int potValue = analogRead(potPin);            // Read potentiometer (0-1023)
  int pwmValue = map(abs(potValue - 512), 0, 512, 0, 255); // Calculate PWM value based on deviation from center
  pwmValue = constrain(pwmValue, 0, 200);       // Constrain to a safe max speed (e.g., 200/255)

  // Determine direction based on potentiometer position
  if (potValue > 562) { // Clockwise (Threshold above center)
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    Serial.print("Direction: CW | ");
  } else if (potValue < 462) { // Counter-Clockwise (Threshold below center)
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    Serial.print("Direction: CCW | ");
  } else { // Stop (Dead zone in the center)
    digitalWrite(in1, LOW);
    digitalWrite(in2, LOW);
    pwmValue = 0;
    Serial.print("Direction: STOP | ");
  }

  analogWrite(enA, pwmValue); // Set motor speed

  Serial.print("Pot Value: ");
  Serial.print(potValue);
  Serial.print(" | PWM Value: ");
  Serial.println(pwmValue);
  delay(50); // Short delay for stability
}