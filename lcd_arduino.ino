#include <Wire.h>
#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2; // Pins for LCD screen
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

char screen[32]; // Array used for LCD screen

byte playerRun1[8] = {
  B00100, B01110, B00100, B01110, B10100, B00110, B01001, B10001 // First frame for player character pixel grid
};

byte playerRun2[8] = {
  B00100, B01110, B00100, B01110, B00101, B01100, B10010, B10001 // Second frame for player character pixel grid
};

byte obstacleChar[8] = {
  B00100, B01110, B11111, B11111, B11111, B01110, B00100, B00000 // Spiky obstacle pixel grid
};

void setup() {
  Wire.begin(0x09); // Initialize for I2C communication
  Wire.onReceive(receiveData);

  lcd.begin(16, 2);

  // Creates custom characters for the player and obstacle for the LCD
  lcd.createChar(0, playerRun1);
  lcd.createChar(1, playerRun2);
  lcd.createChar(2, obstacleChar);
}

void loop() {}

void receiveData(int count) {
  for (int i = 0; i < 32 && Wire.available(); i++) { // Read in data about the screen from the game logic Arduino
    screen[i] = Wire.read();
  }
  draw(); // Draw the received screen data
}

void draw() {
  lcd.setCursor(0, 0);
  for (int i = 0; i < 16; i++) lcd.write(screen[i]); // Update the upper row of the LCD screen

  lcd.setCursor(0, 1);
  for (int i = 16; i < 32; i++) lcd.write(screen[i]); // Update the second row of the LCD screen
}