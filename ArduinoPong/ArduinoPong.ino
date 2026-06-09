/*
  Arduino Pong (Two-Player OLED Edition)

  A two-player Pong game for the Arduino with a 128x64 SSD1306 OLED display.
  Each player moves a paddle with a potentiometer. One button restarts the
  game and another pauses and resumes it. First player to 3 points wins.

  Hardware:
    Left potentiometer wiper  -> A0
    Right potentiometer wiper -> A1
    Restart button            -> D2 (uses internal pull-up, other leg to GND)
    Pause button              -> D3 (uses internal pull-up, other leg to GND)
    OLED display              -> I2C (SDA, SCL), address 0x3C

  Libraries: Adafruit GFX, Adafruit SSD1306, Adafruit BusIO
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// Define pins
const int leftPotPin = A0;  // Left paddle
const int rightPotPin = A1;  // Right paddle
const int buttonPin1 = 2;    // Button to restart game
const int buttonPin2 = 3;    // Button to pause/unpause the game

// OLED display settings
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// Game settings
const int paddleWidth = 2;  
const int paddleHeight = 15;  
const int ballSize = 3;
int leftPaddleY, rightPaddleY;
int ballX, ballY, ballSpeedX, ballSpeedY;
int leftScore = 0, rightScore = 0;
const int winningScore = 3;

// Debounce variables
unsigned long lastButtonPress1 = 0;
unsigned long lastButtonPress2 = 0;
unsigned long debounceDelay = 200; 

// Ball speed settings
float ballSpeedXDefault = 2.75;  // Increased initial horizontal speed
float ballSpeedYDefault = 2.75;  // Increased initial vertical speed

// Game states
bool gamePaused = false;
bool gameOver = false; 

// Speed multiplier for paddle movement
float paddleSpeedMultiplier = 1.5;  // Increase to make paddles move faster

void setup() {
  // Initialize OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;);  // Stop here if OLED initialization fails
  }
  display.display();
  delay(2000);  // Wait for the screen to initialize

  pinMode(buttonPin1, INPUT_PULLUP); // Button 1 for game reset
  pinMode(buttonPin2, INPUT_PULLUP); // Button 2 for pause/unpause

  // Initialize game state
  resetGame();
}

void loop() {
  // If the game is over, do nothing until the reset button is pressed
  if (gameOver) {
    int buttonState1 = digitalRead(buttonPin1);
    if (buttonState1 == LOW && (millis() - lastButtonPress1) > debounceDelay) {
      lastButtonPress1 = millis();
      resetGame();  // Reset the game when button 1 is pressed
    }
    return;  // Skip the rest of the loop until the game is reset
  }

  // Read potentiometer values (0-1023)
  int leftValue = analogRead(leftPotPin);
  int rightValue = analogRead(rightPotPin);

  // Map potentiometer values to paddle positions (0 to 54 for vertical movement)
  leftPaddleY = map(leftValue, 0, 1023, 0, SCREEN_HEIGHT - paddleHeight) * paddleSpeedMultiplier;
  rightPaddleY = map(rightValue, 0, 1023, 0, SCREEN_HEIGHT - paddleHeight) * paddleSpeedMultiplier;

  // Optional: Constrain paddle positions to stay within the screen
  leftPaddleY = constrain(leftPaddleY, 0, SCREEN_HEIGHT - paddleHeight);
  rightPaddleY = constrain(rightPaddleY, 0, SCREEN_HEIGHT - paddleHeight);

  // Read button state for resetting game (button 1)
  int buttonState1 = digitalRead(buttonPin1);
  if (buttonState1 == LOW && (millis() - lastButtonPress1) > debounceDelay) {
    lastButtonPress1 = millis();
    resetGame();  // Reset the game when button 1 is pressed
  }

  // Read button state for pausing/unpausing (button 2)
  int buttonState2 = digitalRead(buttonPin2);
  if (buttonState2 == LOW && (millis() - lastButtonPress2) > debounceDelay) {
    lastButtonPress2 = millis();
    gamePaused = !gamePaused;  // Toggle pause state when button 2 is pressed
  }

  if (gamePaused) {
    // Display "Game Paused" message when the game is paused
    display.clearDisplay();
    display.setCursor(30, 30);
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.println("Game Paused");
    display.display();
    return;  // Skip the rest of the loop and freeze the game
  }

  // Move the ball
  ballX += ballSpeedX;
  ballY += ballSpeedY;

  // Ball collision with top and bottom walls
  if (ballY <= 0 || ballY >= SCREEN_HEIGHT - ballSize) {
    ballSpeedY = -ballSpeedY;
  }

  // Ball collision with paddles
  if ((ballX <= paddleWidth && ballY >= leftPaddleY && ballY <= leftPaddleY + paddleHeight) ||
      (ballX >= SCREEN_WIDTH - paddleWidth - ballSize && ballY >= rightPaddleY && ballY <= rightPaddleY + paddleHeight)) {
    ballSpeedX = -ballSpeedX;
  }

  // Ball out of bounds (left or right side)
  if (ballX <= 0) {
    rightScore++;  // Right player scores a point
    if (rightScore >= winningScore) {
      showWinner("Player 1");
    }
    resetBall();
  }
  if (ballX >= SCREEN_WIDTH) {
    leftScore++;   // Left player scores a point
    if (leftScore >= winningScore) {
      showWinner("Player 2");
    }
    resetBall();
  }

  // Draw everything
  display.clearDisplay();

  // Draw paddles
  display.fillRect(0, leftPaddleY, paddleWidth, paddleHeight, WHITE);
  display.fillRect(SCREEN_WIDTH - paddleWidth, rightPaddleY, paddleWidth, paddleHeight, WHITE);

  // Draw ball
  display.fillRect(ballX, ballY, ballSize, ballSize, WHITE);

  // Draw score at the top in "0 : 0" format
  display.setCursor(50, 5);  // Position the score at the top of the screen
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.print(leftScore);
  display.print(" : ");
  display.println(rightScore);

  display.display();
  delay(10);  // Small delay for ball movement smoothness
}

void resetBall() {
  ballX = SCREEN_WIDTH / 2 - ballSize / 2;
  ballY = SCREEN_HEIGHT / 2 - ballSize / 2;

  // Set the ball's initial speed (increase initial speed here)
  ballSpeedX = ballSpeedXDefault * (random(0, 2) == 0 ? 1 : -1);  // Random horizontal direction and speed
  ballSpeedY = ballSpeedYDefault * (random(0, 2) == 0 ? 1 : -1);  // Random vertical direction and speed

  // Wait briefly before ball starts moving again
  delay(500);
}

void resetGame() {
  leftScore = 0;
  rightScore = 0;
  gameOver = false;  // Reset game over state
  resetBall();
}

void showWinner(const char* winner) {
  gameOver = true;  // Set the game as over when a winner is displayed
  display.clearDisplay();
  display.setTextSize(1);  // Make the text slightly smaller
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(30, 20);  // Set cursor for first part of the winner text
  display.println(winner);    // Print "Left Player" or "Right Player"

  display.setCursor(30, 40);  // Set cursor for the "Wins!" part
  display.println("Wins!");

  display.display();
  delay(3000); 
}
