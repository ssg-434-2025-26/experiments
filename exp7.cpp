// Ultrasonic Distance Measurement with Proximity Alert

const int trigPin = 9;
const int echoPin = 10;
const int greenLed = 6;
const int redLed = 7;
const int buzzer = 5;

// Variables for distance calculation
long duration;
int distance;
int previousDistance = 0;
const int SMOOTHING_FACTOR = 5; // For moving average filter

void setup() {
 pinMode(trigPin, OUTPUT);
 pinMode(echoPin, INPUT);
 pinMode(greenLed, OUTPUT);
 pinMode(redLed, OUTPUT);
 pinMode(buzzer, OUTPUT);
 
 Serial.begin(9600);
 Serial.println("Ultrasonic Distance Measurement");
}

void loop() {
 // Clear the trigPin
 digitalWrite(trigPin, LOW);
 delayMicroseconds(2);
 
 // Set trigPin HIGH for 10 microseconds
 digitalWrite(trigPin, HIGH);
 delayMicroseconds(10);
 digitalWrite(trigPin, LOW);
 
 // Read the echoPin, returns the sound wave travel time in microseconds
 duration = pulseIn(echoPin, HIGH);
 
 // Calculate distance (in cm)
 distance = duration * 0.0343 / 2;
 
 // Apply simple moving average filter for stable readings
 distance = (previousDistance * (SMOOTHING_FACTOR - 1) + distance) / SMOOTHING_FACTOR;
 previousDistance = distance;
 
 // Display distance on Serial Monitor
 Serial.print("Distance: ");
 Serial.print(distance);
 Serial.println(" cm");
 
 // Proximity alert logic
 if (distance > 50) {
// Safe distance - Green LED on
digitalWrite(greenLed, HIGH);
digitalWrite(redLed, LOW);
noTone(buzzer);
 } 
 else if (distance <= 50 && distance > 20) {
// Warning distance - Both LEDs off
digitalWrite(greenLed, LOW);
digitalWrite(redLed, LOW);
noTone(buzzer);
 }
 else if (distance <= 20 && distance > 10) {
// Close distance - Red LED on, slow beep
digitalWrite(greenLed, LOW);
digitalWrite(redLed, HIGH);
tone(buzzer, 1000, 200);
delay(500);
 }
 else if (distance <= 10) {
// Very close - Red LED on, fast beep
 digitalWrite(greenLed, LOW);
 digitalWrite(redLed, HIGH);
tone(buzzer, 2000, 100);
delay(200);
 }
 
 delay(100); // Short delay between measurements
}