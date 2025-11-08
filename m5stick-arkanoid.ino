#include <M5StickCPlus.h>

#define SCREEN_WIDTH 135
#define SCREEN_HEIGHT 240
#define PADDLE_WIDTH 30
#define PADDLE_HEIGHT 5
#define BALL_SIZE 5
#define BRICK_ROWS 5
#define BRICK_COLS 4
#define BRICK_WIDTH 30
#define BRICK_HEIGHT 10
#define BUZZER_PIN 2

int paddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
int paddleY = SCREEN_HEIGHT - 20;
int prevPaddleX = paddleX;

int ballX = SCREEN_WIDTH / 2;
int ballY = SCREEN_HEIGHT / 2;
int prevBallX = ballX;
int prevBallY = ballY;
int ballDX = 3;
int ballDY = -3;

bool bricks[BRICK_ROWS][BRICK_COLS];
bool gameOver = false;
bool gameWon = false;

void setup() {
  M5.begin();
  M5.Lcd.setRotation(0);  // Portrait mode
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setTextColor(WHITE);
  M5.Lcd.setTextSize(2);
  pinMode(BUZZER_PIN, OUTPUT);
  initBricks();
}

void loop() {
  M5.update();

  if (gameOver || gameWon) {
    showEndMessage();
    if (M5.BtnA.wasPressed() || M5.BtnB.wasPressed()) {
      resetGame();
    }
    delay(1000);
    return;
  }

  movePaddle();
  moveBall();
  drawGame();
  delay(50);
}

void initBricks() {
  for (int i = 0; i < BRICK_ROWS; i++) {
    for (int j = 0; j < BRICK_COLS; j++) {
      bricks[i][j] = true;
      drawBrick(i, j);
    }
  }
}

void drawBrick(int i, int j) {
  int brickX = j * BRICK_WIDTH + 5;
  int brickY = i * BRICK_HEIGHT + 10;
  M5.Lcd.fillRect(brickX, brickY, BRICK_WIDTH - 2, BRICK_HEIGHT - 2, RED);
}

void eraseBrick(int i, int j) {
  int brickX = j * BRICK_WIDTH + 5;
  int brickY = i * BRICK_HEIGHT + 10;
  M5.Lcd.fillRect(brickX, brickY, BRICK_WIDTH - 2, BRICK_HEIGHT - 2, BLACK);
}

void movePaddle() {
  prevPaddleX = paddleX;

  if (M5.BtnA.isPressed()) {
    paddleX -= 5;
    if (paddleX < 0) paddleX = 0;
  }
  if (M5.BtnB.isPressed()) {
    paddleX += 5;
    if (paddleX + PADDLE_WIDTH > SCREEN_WIDTH) paddleX = SCREEN_WIDTH - PADDLE_WIDTH;
  }
}

void moveBall() {
  prevBallX = ballX;
  prevBallY = ballY;

  ballX += ballDX;
  ballY += ballDY;

  // Wall collision
  if (ballX <= 0 || ballX + BALL_SIZE >= SCREEN_WIDTH) {
    ballDX = -ballDX;
    playWallHit();
  }
  if (ballY <= 0) {
    ballDY = -ballDY;
    playWallHit();
  }

  // Paddle collision
  if (ballY + BALL_SIZE >= paddleY &&
      ballX + BALL_SIZE >= paddleX &&
      ballX <= paddleX + PADDLE_WIDTH) {
    ballDY = -ballDY;
    playPaddleHit();
  }

  // Brick collision
  for (int i = 0; i < BRICK_ROWS; i++) {
    for (int j = 0; j < BRICK_COLS; j++) {
      if (bricks[i][j]) {
        int brickX = j * BRICK_WIDTH + 5;
        int brickY = i * BRICK_HEIGHT + 10;
        if (ballX + BALL_SIZE > brickX && ballX < brickX + BRICK_WIDTH &&
            ballY + BALL_SIZE > brickY && ballY < brickY + BRICK_HEIGHT) {
          bricks[i][j] = false;
          ballDY = -ballDY;
          eraseBrick(i, j);
          playBrickHit();
        }
      }
    }
  }

  // Check win
  if (checkWin()) {
    gameWon = true;
    playGameWon();
  }

  // Check loss
  if (ballY > SCREEN_HEIGHT) {
    gameOver = true;
    playGameOver();
  }
}

bool checkWin() {
  for (int i = 0; i < BRICK_ROWS; i++) {
    for (int j = 0; j < BRICK_COLS; j++) {
      if (bricks[i][j]) return false;
    }
  }
  return true;
}

void drawGame() {
  // Erase previous ball and paddle
  M5.Lcd.fillCircle(prevBallX, prevBallY, BALL_SIZE, BLACK);
  M5.Lcd.fillRect(prevPaddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, BLACK);

  // Draw paddle
  M5.Lcd.fillRect(paddleX, paddleY, PADDLE_WIDTH, PADDLE_HEIGHT, BLUE);

  // Draw ball
  M5.Lcd.fillCircle(ballX, ballY, BALL_SIZE, WHITE);
}

void showEndMessage() {
  M5.Lcd.fillScreen(BLACK);
  M5.Lcd.setCursor(10, 100);
  if (gameWon) {
    M5.Lcd.print("YOU WIN!");
  } else {
    M5.Lcd.print("GAME OVER");
  }
  M5.Lcd.setCursor(10, 140);
  M5.Lcd.print("Press A or B");
}

void resetGame() {
  paddleX = SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2;
  ballX = SCREEN_WIDTH / 2;
  ballY = SCREEN_HEIGHT / 2;
  ballDX = 3;
  ballDY = -3;
  gameOver = false;
  gameWon = false;
  M5.Lcd.fillScreen(BLACK);
  initBricks();
}

// Sound functions
void playTone(int freq, int duration) {
  tone(BUZZER_PIN, freq, duration);
}

void playPaddleHit() {
  playTone(1000, 50);
}

void playBrickHit() {
  playTone(1500, 50);
}

void playWallHit() {
  playTone(800, 30);
}

void playGameOver() {
  playTone(400, 500);
}

void playGameWon() {
  playTone(2000, 500);
}
