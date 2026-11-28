// Team Member Information
// Name: Madeleine Marshe   NetID: mmars
// Name: Daniel Bautista    NetID: dbaut5
// Name: Sardik Kataria     NetID: skatar7
// Project Name: Arduino Handheld Gaming Device
// Abstract
// Our project idea is a handheld gaming device built using three Arduinos. The 
// device will include physical controls, a small display, and audio output.
// Responsibilities will be distributed among the Arduinos, separating input 
// processing, display management, and a combination of game logic and sound
// generation. The Arduinos will communicate using the I2C protocol. The gaming
// device will feature a simple built-in endless-runner game designed as a state
// machine utilizing a custom rendering pipeline.

#include <Wire.h>

#define INPUT_ADDR 0x08 // Address for the input Arduino
#define LCD_ADDR 0x09 // Address for the LCD Arduino

// Pins for LEDs and buzzer
int led1 = 11;
int led2 = 10;
int led3 = 9;
int buzzer = 2;

// Pins for RGB LED
int redLed = 3;
int greenLed = 5;
int blueLed = 6;

int startState = LOW; // Tracks the state of the start button
int homeState = LOW; // Tracks the state of the home button

char screen[32]; // Array used to update the LCD screen

enum GameState { HOME, PLAYING, GAME_OVER }; // Console is either in home, playing, or game over state
GameState state = HOME; // Console starts at home menu by default

int playerRow = 1; // 0 = top, 1 = bottom
bool isJumping = false; // Tracks whether the user is jumping
unsigned long jumpStart = 0; // Tracks when the user began jumping
unsigned long jumpDuration = 300; // Each jump will last 300 ms

const int maxObstacles = 5; // Max number of obstacles on screen is 5
int obstacleCol[maxObstacles]; // The X position of the obstacles on screen
int obstacleRow[maxObstacles]; // The Y position of the obstacles on screen

unsigned long lastMoveTime = 0; // Tracks when obstacles were last moved
unsigned long moveInterval = 400; // The speed of the obstacle movement

unsigned long lastSpawnTime = 0; // Tracks when an obstacle was last spawned

unsigned long lastAnimTime = 0; // Tracks when user was last "animated"
unsigned long animInterval = 150; // The speed of the player animation

int score = 0; // Tracks user score
int lives = 3; // User starts with 3 lives

bool animFrame = false; // Toggles between the two player sprites

int melody[] = {523, 494, 440, 392}; // Notes for tune that plays upon game over
int durations[] = {150, 150, 150, 300}; // Duration each note in game over tune is played for

int redValues[] = {255, 255, 255, 128, 0, 0, 0, 0, 0, 127, 255, 255, 255}; // Values for the red component of the RGB LED
int greenValues[] = {0, 35, 100, 255, 255, 255, 200, 100, 0, 0, 0, 0, 255}; // Values for the green component of the RGB LED
int blueValues[] = {0, 0, 0, 0, 0, 128, 255, 255, 255, 255, 255, 127, 255}; // Values for the blue component of the RGB LED

int melodyIndex = 0; // Current index in the game over melody
bool isPlayingMelody = false; // Tracks whether the game over melody is currently playing
unsigned long lastNoteTime = 0; // Tracks how long a given note has been playing for

void setup() {
  Wire.begin(); // Initialize for I2C communication

  pinMode(led1, OUTPUT);
  pinMode(led2, OUTPUT);
  pinMode(led3, OUTPUT);
  pinMode(buzzer, OUTPUT);

  pinMode(redLed, OUTPUT);
  pinMode(greenLed, OUTPUT);
  pinMode(blueLed, OUTPUT);

  resetObstacles();
  showHome();
}

void loop() {
  readInputI2C(); // Read in button and joystick input from input Arduino
  updateMelody(); // Plays a game over melody once a user has lost all their lives

  switch (state) {
    case HOME: // State for the home menu
      if (startState == HIGH) { // Starts the game when the user presses the start button
        startGame();
      }
      break;

    case PLAYING: // State for in-game
      updateGame(); // Continuously updates the game
      break;

    case GAME_OVER: // State for game-over screen
      if (homeState == HIGH) { // Returns to the home menu when the user presses the home menu
        showHome();
      }
      break;
  }
}

void readInputI2C() {
  Wire.requestFrom(INPUT_ADDR, 3); // Requests three bytes from the input Arduino

  if (Wire.available() == 3) { // Reads joystick + pushbutton input from the input Arduino
    byte yDir = Wire.read();
    byte start = Wire.read();
    byte home = Wire.read();

    if (yDir == 1 && !isJumping) { // If the user is not already jumping and moves the joystick up, they will jump
      isJumping = true;
      playerRow = 0;
      jumpStart = millis();
    }

    // Updates the start state and home state based on user input
    startState = start;
    homeState = home;
  }
}

void showHome() {
  state = HOME;
  
  for (int i = 0; i < 32; i++) screen[i] = ' '; // Clear the screen

  String title = "Endless Runner";
  for (int i = 0; i < title.length(); i++) screen[i] = title[i]; // Update screen array to contain the title string

  String msg = "Press Start";
  for (int i = 0; i < msg.length(); i++) screen[16 + i] = msg[i]; // Update screen array to contain the message string

  sendToLCD(); // Send updated screen array to the LCD Arduino
}

void startGame() {
  // Updates variables back to default values at game start
  state = PLAYING;
  score = 0;
  lives = 3;
  playerRow = 1;

  resetObstacles();
  updateLifeLEDs();
}

void gameOver() {
  state = GAME_OVER;

  for (int i = 0; i < 32; i++) screen[i] = ' '; // Clear the screen

  String msg1 = "GAME OVER";
  for (int i = 0; i < msg1.length(); i++) screen[i] = msg1[i]; // Update screen array to contain message 1 string

  String msg2 = "Score: " + String(score);
  for (int i = 0; i < msg2.length(); i++) screen[16 + i] = msg2[i]; // Update screen array to contain message 2 string

  sendToLCD(); // Send updated screen array to the LCD Arduino

  // Turn off all LEDs to represent all three lives have been lost
  digitalWrite(led1, LOW);
  digitalWrite(led2, LOW);
  digitalWrite(led3, LOW);

  // Dim the RGB LED
  analogWrite(redLed, 0);
  analogWrite(greenLed, 0);
  analogWrite(blueLed, 0);
  
  // Setup to begin playing the game over melody
  melodyIndex = 0;
  isPlayingMelody = true;
  lastNoteTime = millis();

  tone(buzzer, melody[0]);
}

void updateGame() {
  unsigned long curr = millis();

  if (curr - lastMoveTime > moveInterval) { // Move obstacles at interval
    lastMoveTime = curr;
    moveObstacles();
    checkCollision(); // Check to see if a collision has occurred

    if (state == GAME_OVER) return; // If the user has lost all their lives, return

    drawGame(); // Draw the updated game
    score++; // Increase score

    if (moveInterval > 150) moveInterval -= 5; // Increase difficulty
  }

  // Spawn obstacles based on speed
  unsigned long spawnInterval = moveInterval * 4;
  if (curr - lastSpawnTime > spawnInterval) {
    lastSpawnTime = curr;
    spawnObstacle();
  }

  // End jump after 300 ms
  if (isJumping && (curr - jumpStart > jumpDuration)) {
    isJumping = false;
    playerRow = 1;
  }

  // "Animate" player by changing their pixel grid
  if (curr - lastAnimTime > animInterval) {
    lastAnimTime = curr;
    animFrame = !animFrame;
  }

  updateRGB(); // Update the color of the RGB LED based on player score
}

void resetObstacles() {
  for (int i = 0; i < maxObstacles; i++) { // Renders the oldest obstacle inactive so a new obstacle can be spawned
    obstacleCol[i] = -1;
  }
}

void spawnObstacle() {
  for (int i = 0; i < maxObstacles; i++) { // Spawns in obstacles from the right side of the screen in a random row
    if (obstacleCol[i] < 0) {
      obstacleCol[i] = 15;
      obstacleRow[i] = random(0, 2);
      break;
    }
  }
}

void moveObstacles() {
  for (int i = 0; i < maxObstacles; i++) { // Moves obstacles from the right to the left side of the screen
    if (obstacleCol[i] >= 0) {
      obstacleCol[i]--;
    }
  }
}

void checkCollision() {
  for (int i = 0; i < maxObstacles; i++) {
    if (obstacleCol[i] == 0 && obstacleRow[i] == playerRow) { // If the player character and obstacle are in the same position, a collision occurs
      lives--; // Player loses a life
      obstacleCol[i] = -1; // The relevant obstacle is rendered inactive

      tone(buzzer, 800, 100); // Buzzer will beep when a collision takes place
      updateLifeLEDs(); // Update the LEDs representing how many lives the user has accordingly

      if (lives <= 0) { // If the user has lost all their lives, the game ends
        gameOver();
      }
    }
  }
}

void drawGame() {
  for (int i = 0; i < 32; i++) screen[i] = ' '; // Clear the screen

  screen[playerRow * 16 + 0] = animFrame ? 0 : 1; // Updates the screen array to add the player character, going back and forth between their two pixel grids

  for (int i = 0; i < maxObstacles; i++) {
    if (obstacleCol[i] >= 0) {
      screen[obstacleRow[i] * 16 + obstacleCol[i]] = 2; // Updates the screen array to add the obstacles
    }
  }

  String s = String(score);
  for (int i = 0; i < s.length(); i++) { // Updates the screen array to add the score
    screen[10 + i] = s[i];
  }

  sendToLCD(); // Sends the updated screen array to the LCD Arduino
}

void sendToLCD() {
  Wire.beginTransmission(LCD_ADDR);
  for (int i = 0; i < 32; i++) Wire.write(screen[i]); // Sends over information about the LCD screen to the LCD Arduino
  Wire.endTransmission();
}

void updateLifeLEDs() {
  digitalWrite(led1, lives >= 1); // First LED turns off when there is less than 1 life remaining
  digitalWrite(led2, lives >= 2); // Second LED turns off when there are less than 2 lives remaining
  digitalWrite(led3, lives >= 3); // Third LED turns off when there are less than 3 lives remaining
}

void updateRGB() {
  int colorIndex = score / 100; // The RGB LED's color is based upon user score; it changes every 100 points
  if (colorIndex > 12) colorIndex = 12; // RGB LED does not change beyond 1200 points

  int r = redValues[colorIndex]; // Accesses relevant value for the red component
  int g = greenValues[colorIndex]; // Accesses relevant value for the green component
  int b = blueValues[colorIndex]; // Accesses relevant value for the blue component

  analogWrite(redLed, r); // Updates red value for the RGB LED
  analogWrite(greenLed, g); // Updates green value for the RGB LED
  analogWrite(blueLed, b); // Updates blue value for the RGB LED
}

void updateMelody() {
  if (!isPlayingMelody) return; // Do not play melody if a game over hasn't just been reached
  
  unsigned long curr = millis();
  if (curr - lastNoteTime >= durations[melodyIndex] + 50) { // Iterates through each note in the melody based on its corresponding duration
    melodyIndex++;

    if (melodyIndex >= 4) { // Once all notes in the melody have been played, silence buzzer and return
      noTone(buzzer);
      isPlayingMelody = false;
      return;
    }

    tone(buzzer, melody[melodyIndex]); // Plays the current note in the melody array
    lastNoteTime = curr; // Updates the amount of time the current note has been playing for
  }
}