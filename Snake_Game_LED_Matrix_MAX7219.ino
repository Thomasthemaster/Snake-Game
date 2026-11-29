/*
Snake Game
Made on 11/27/2026
By Thomas Hung

Uses a MAX7219 LED Matrix with the LedControl Library Version 1.0.6

The joystick mechanics are modified because the LED Matrix was plugged into a solderless breadboard at the time, 
causing all display to be 90 degrees counterclockwise from the actual desired display. Instead of changing everything,
the only thing that was modified was the direction mechanics, so joystick movement aligns. (e.g. Go to the right on joystick
makes it go down in the code because the orientation is off). If you also have this issue, set the boolean "rot90cw" below 
this comment to "true". Otherwise, keep it false.

WOKWI VERSION: WOKWI ONLY HAS A SET OF FOUR LED MATRICES
AT TIME OF CREATION. THE REST OF THE THREE MATRICES IN
THIS SIMULATION ARE ILLUMINATED TO MARK BOUNDARIES, AND
KEEP 8X8 PLAYING BOARD SIZE.
*/
bool rot90cw = false;
bool rot90ccw = false;

#include <LedControl.h>
#include <LiquidCrystal_I2C.h>

// PINS & OBJECTS
LedControl matrix = LedControl(11, 13, 10, 1);
LiquidCrystal_I2C lcd(0x27, 16, 2);

int xPin = A6;
int yPin = A7;
int swPin = A0;
int buzzPin = A3;

// LOGIC & MECHANICS
int direction = 1; // 0 = NORTH (UP), 1 = EAST (RIGHT), 2 = SOUTH (DOWN), 3 = WEST (LEFT)
int nextDirection = 1;
bool turnMade = false;
int xVal;
int yVal;
int swVal;
bool gameOver = false;
unsigned long prevMove = 0;
unsigned long moveInterval = 550;
int snakeLength = 3;
int snakeX[64];
int snakeY[64];
int foodX;
int foodY;

bool board[8][8] = {0};

void readJoystick() {
  xVal = analogRead(xPin);
  yVal = analogRead(yPin);
  swVal = digitalRead(swPin);
}

void renderBoard() {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      matrix.setLed(0, y, x, board[y][x]);
    }
  }
}

void resetSnake() {
  snakeX[0] = 3;
  snakeY[0] = 3;

  snakeX[1] = 2;
  snakeY[1] = 3;

  snakeX[2] = 1;
  snakeY[2] = 3;
}

void moveSnake() {
  int nextX = snakeX[0];
  int nextY = snakeY[0];
  if (direction == 0) {
    nextY--;
  }
  else if (direction == 1) {
    nextX++;
  }
  else if (direction == 2) {
    nextY++;
  }
  else {
    nextX--;
  }
  bool hitWall = (nextX < 0 || nextX > 7 || nextY < 0 || nextY > 7);
  if (hitWall) {
    gameOver = true;
    return;
  }
  bool ateFood = (nextX == foodX && nextY == foodY);
  bool hitSelf = false;
  for (int i = 1; i < (ateFood ? snakeLength : snakeLength - 1); i++) {
    if (nextX == snakeX[i]  && nextY == snakeY[i]) {
      hitSelf = true;
    }
  }
  if (hitSelf) {
    gameOver = true;
    return;
  }
  if (ateFood && snakeLength < 64) {
    snakeLength++;
    eatSound();
  }
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }
  snakeX[0] = nextX;
  snakeY[0] = nextY;
  if (ateFood) {
    spawnFood();
  }
}

void eatSound() {
  tone(buzzPin, 1000, 65);
  delay(85);
  tone(buzzPin, 650, 90);
  delay(100);
  noTone(buzzPin);
}

void gameOverSound() {
  tone(buzzPin, 900, 180);
  delay(200);
  tone(buzzPin, 650, 220);
  delay(240);
  tone(buzzPin, 400, 400);
  delay(420);
  noTone(buzzPin);
}

void updateDirection() {
  int newDirection = direction;
  bool dirChangeRequested = false;
  readJoystick();
  if (xVal >= 900) {
    newDirection = 1;
    dirChangeRequested = true;
  }
  else if (xVal <= 123) {
    newDirection = 3;
    dirChangeRequested = true;
  }
  else if (yVal >= 900) {
    newDirection = 2;
    dirChangeRequested = true;  // update this function if your joystick readings are different
  }
  else if (yVal <= 123) {
    newDirection = 0;
    dirChangeRequested = true;
  }

  if (dirChangeRequested) {
    if (rot90cw) {
      newDirection = (newDirection + 1) % 4;
    }
    else if (rot90ccw) {
      newDirection = (newDirection + 3) % 4;
    }
    if (!turnMade && newDirection != (direction + 2) % 4) {
      nextDirection = newDirection;
      turnMade = true;
    }
  }
}

void restartGame() {
  gameOver = false;
  snakeLength = 3;
  direction = 1;
  nextDirection = 1;
  turnMade = false;
  prevMove = millis();
  lcd.clear();
  resetSnake();
  spawnFood();
  updateBoard();
}

void spawnFood() {
  bool occupied = false;
  do {
    foodX = random(0, 8);
    foodY = random(0, 8);

    occupied = false;

    for (int i = 0; i < snakeLength; i++) {
      if (foodX == snakeX[i] && foodY == snakeY[i]) {
        occupied = true;
      }
    }
  }
  while (occupied == true);
}

void updateBoard() {
  for (int y = 0; y < 8; y++) {
    for (int x = 0; x < 8; x++) {
      board[y][x] = false;
    }
  }
  for (int i = 0; i < snakeLength; i++) {
    board[snakeY[i]][snakeX[i]] = true;
  }
  board[foodY][foodX] = true;
  renderBoard();
}

void setup() {
  matrix.shutdown(0, false);
  matrix.setIntensity(0, 7);
  matrix.clearDisplay(0);

  lcd.init();
  lcd.backlight();
  lcd.clear();

  randomSeed(analogRead(A1));
  pinMode(xPin, INPUT);
  pinMode(yPin, INPUT);
  pinMode(swPin, INPUT_PULLUP);
  
  resetSnake();
  spawnFood();
  updateBoard();
}

void loop() {
  if (gameOver == false) {
    updateDirection();
    if (millis() - prevMove >= moveInterval) {
      prevMove = millis();
      direction = nextDirection;
      turnMade = false;
      moveSnake();
      updateBoard();
    }
    lcd.home();
    lcd.print("Score: ");
    lcd.print(snakeLength - 3);
  }
  else {
    lcd.setCursor(0, 1);
    lcd.print("Game Over!");
    gameOverSound();
    swVal = digitalRead(swPin);
    while (swVal == 1) {
      swVal = digitalRead(swPin);
    }
    restartGame();
  }
}
