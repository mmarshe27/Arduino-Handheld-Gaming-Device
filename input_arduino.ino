#include <Wire.h>

// Pins for the y axis of the joystick and the pushbuttons
#define VRY_PIN A0
int startButton = 7;
int homeButton = 4;

bool wasUp = false; // Tracks whether the joystick was most recently in the up position

int startState = LOW; // The state of the pushbutton for starting the game; set to low by default
int lastStartReading = LOW; // The most recent state of the start pushbutton
unsigned long startDebounceTime = 0; // Debouncing timer for the start pushbutton

int homeState = LOW; // The state of the pushbutton for returning to the home menu; set to low by default
int lastHomeReading = LOW; // The most recent state of the home pushbutton
unsigned long homeDebounceTime = 0; // Debouncing timer for the home pushbutton

unsigned long debounceDelay = 50; // Pushbuttons are debounced for 50 ms

void setup() {
  Wire.begin(0x08); // Initialize for I2C communication
  Wire.onRequest(sendData);

  pinMode(startButton, INPUT);
  pinMode(homeButton, INPUT);
}

void loop() {}

void sendData() {
  int y = analogRead(VRY_PIN); // Reads in the input from the y axis of the joystick
  bool isUp = (y < 300); // If the value from the y axis is less than 300, it has been moved upward

  byte yDir = (isUp && !wasUp) ? 1 : 0; // Set to 1 when the joystick goes from down to up to determine whether player character will jump
  wasUp = isUp; // Update the wasUp variable to the current y axis position

  byte startReading = digitalRead(startButton); // Read in the input from the start pushbutton
  if (startReading != lastStartReading) { // If the input is different from the most recent reading, begin the debouncing process
    startDebounceTime = millis();
  }
  if ((millis() - startDebounceTime) > debounceDelay) { // Debounce the input to ensure validity
    startState = startReading; // Set the state of the start button equal to the value that has been read in once it has been successfully debounced
  }
  lastStartReading = startReading; // Update the value of the last start reading

  int homeReading = digitalRead(homeButton); // Read in the input from the home pushbutton
  if (homeReading != lastHomeReading) { // If the input is different from the most recent reading, begin the debouncing process
    homeDebounceTime = millis();
  }
  if ((millis() - homeDebounceTime) > debounceDelay) { // Debounce the input to ensure validity
    homeState = homeReading; // Set the state of the home button equal to the value that has been read in once it has been successfully debounced
  }
  lastHomeReading = homeReading; // Update the value of the last home reading

  Wire.write(yDir); // Send the y axis information to the game logic Arduino
  Wire.write(startState); // Send the start button state to the game logic Arduino
  Wire.write(homeState); // Send the home button state to the game logic Arduino
}
