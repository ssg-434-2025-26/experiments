// LED Matrix Display Control with MAX7219

#include <LedControl.h>

/*
 * Pin connections:
 * DIN to Pin 11
 * CLK to Pin 12 
 * CS to Pin 10
 * Create LedControl object
 */
LedControl lc = LedControl(11, 13, 10, 1); // DIN, CLK, CS, Number of MAX7219 modules

// Animation frames
byte heart[8] = {
  B00000000,
  B01100110,
  B11111111,
  B11111111,
  B01111110,
  B00111100,
  B00011000,
  B00000000
};

byte smiley[8] = {
  B00111100,
  B01000010,
  B10100101,
  B10000001,
  B10100101,
  B10011001,
  B01000010,
  B00111100
};

byte arrow[8] = {
  B00001000,
  B00001100,
  B00001110,
  B11111111,
  B11111111,
  B00001110,
  B00001100,
  B00001000
};

// Scrolling text pattern "HELLO"
byte scrollText[][8] = {
  {B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000, B00000000}, // Space
  {B00000000, B01101110, B10010001, B10010001, B10010001, B11111111, B00000000, B00000000}, // H
  {B00000000, B10000001, B10000001, B11111111, B11111111, B10000001, B10000001, B00000000}, // E
  {B00000000, B11111110, B11111111, B00000001, B00000001, B11111111, B11111110, B00000000}, // L
  {B00000000, B11111110, B11111111, B00000001, B00000001, B11111111, B11111110, B00000000}, // L
  {B00000000, B01111100, B11111110, B10000011, B10000011, B11111110, B01111100, B00000000}  // O
};

void setup() {
  // Initialize the MAX7219 device
  lc.shutdown(0, false);    // Wake up display
  lc.setIntensity(0, 8);    // Set brightness (0-15)
  lc.clearDisplay(0);       // Clear display
  
  Serial.begin(9600);
  Serial.println("LED Matrix Control Ready");
}

void loop() {
  // Display static patterns
  displayPattern(heart);
  delay(1000);
  
  displayPattern(smiley);
  delay(1000);
  
  displayPattern(arrow);
  delay(1000);
  
  // Simple animation - Blinking heart
  for (int i = 0; i < 5; i++) {
    displayPattern(heart);
    delay(300);
    lc.clearDisplay(0);
    delay(300);
  }
  
  // Scrolling text animation
  scrollMessage();
  
  // Bouncing ball animation
  bounceBall();
}

void displayPattern(byte pattern[]) {
  for (int row = 0; row < 8; row++) {
    lc.setRow(0, row, pattern[row]);
  }
}

void scrollMessage() {
  for (int charIndex = 0; charIndex < 6; charIndex++) {
    for (int scrollPos = 0; scrollPos < 8; scrollPos++) {
      for (int row = 0; row < 8; row++) {
        byte value = 0;
        if (scrollPos < 8) {
          value = scrollText[charIndex][row] >> scrollPos;
        }
        if (charIndex < 5 && scrollPos > 0) {
          value |= scrollText[charIndex + 1][row] << (8 - scrollPos);
        }
        lc.setRow(0, row, value);
      }
      delay(150);
    }
  }
}

void bounceBall() {
  int ballPos = 0;
  int direction = 1;
  
  for (int i = 0; i < 30; i++) { // Run animation for 30 frames
    lc.clearDisplay(0);
    
    // Draw ball at current position
    for (int row = 0; row < 8; row++) {
      if (row == ballPos) {
        lc.setRow(0, row, B00011000); // Ball pattern
      }
    }
    
    delay(100);
    
    // Update ball position
    ballPos += direction;
    
    // Reverse direction at boundaries
    if (ballPos >= 7 || ballPos <= 0) {
      direction = -direction;
    }
  }
  
  lc.clearDisplay(0);
}