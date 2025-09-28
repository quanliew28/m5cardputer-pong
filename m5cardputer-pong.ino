#include "M5Cardputer.h"
#include "M5GFX.h"

M5Canvas canvas(&M5Cardputer.Display);

// -------------------- Ball --------------------
float ballX, ballY;
float ballVX, ballVY;
const int ballSize = 10;

// -------------------- Player --------------------
int playerY = 0;
const int playerHeight = 20;
const int playerWidth = 5;
const int playerX = 0;

// -------------------- Opponent --------------------
int opponentY = 0;
const int opponentHeight = 20;
int opponentX;

// -------------------- Display --------------------
int displayWidth, displayHeight;

// -------------------- Timing --------------------
uint32_t lastFrameTime = 0;
float deltaTime = 0.0f;

// ===================================================
// Setup
// ===================================================
void setup() {
  Serial.begin(9600);
  auto cfg = M5.config();
  M5Cardputer.begin(cfg, true);
  M5Cardputer.Display.setRotation(1);

  displayWidth = M5Cardputer.Display.width();
  displayHeight = M5Cardputer.Display.height();

  canvas.createSprite(displayWidth, displayHeight);

  // Initialize ball at center
  ballX = displayWidth / 2.0f;
  ballY = displayHeight / 2.0f;

  // Randomize direction: -1 or +1
  ballVX = (random(0, 2) * 2 - 1) * 100;  // 100 px/s horizontally
  ballVY = (random(0, 2) * 2 - 1) * 60;   //  60 px/s vertically

  // Opponent on the right side
  opponentX = displayWidth - 5;

  // Initialize timing
  lastFrameTime = millis();
}

// ===================================================
// Player Input
// ===================================================
void handlePlayerInput() {
  Keyboard_Class::KeysState status = M5Cardputer.Keyboard.keysState();

  for (auto keyPressed : status.word) {
    if (keyPressed == ';') {  // up
      playerY -= 4;
    }
    if (keyPressed == '.') {  // down
      playerY += 4;
    }
  }

  // Clamp inside screen
  if (playerY < 0) playerY = 0;
  if (playerY > displayHeight - playerHeight) {
    playerY = displayHeight - playerHeight;
  }
}

// ===================================================
// Ball Physics
// ===================================================
void updateBall() {
  ballX += ballVX * deltaTime;
  ballY += ballVY * deltaTime;

  // Bounce top/bottom
  if (ballY <= 0 || ballY >= displayHeight - ballSize) {
    ballVY = -ballVY;
  }

  // --- Paddle Collision ---
  // Player paddle
  if (ballX <= playerX + playerWidth && ballY + ballSize >= playerY && ballY <= playerY + playerHeight) {

    ballX = playerX + playerWidth; 
    ballVX = -ballVX;

    // Calculate relative hit position
    float paddleCenter = playerY + playerHeight / 2.0f;
    float relativeIntersect = (ballY + ballSize / 2.0f) - paddleCenter;
    float normalized = relativeIntersect / (playerHeight / 2.0f);  // -1 to 1

    // Modify vertical velocity
    ballVY = normalized * 120; 
  }

  // Opponent paddle
  if (ballX + ballSize >= opponentX && ballY + ballSize >= opponentY && ballY <= opponentY + opponentHeight) {
    ballX = opponentX - ballSize; 
    ballVX = -ballVX;
  }
}

// ===================================================
// Opponent AI
// ===================================================
void updateOpponent() {
  int opponentCenter = opponentY + opponentHeight / 2;

  if (ballY < opponentCenter) {
    opponentY -= 2;
  } else if (ballY > opponentCenter) {
    opponentY += 2;
  }

  // Clamp inside screen
  if (opponentY < 0) opponentY = 0;
  if (opponentY > displayHeight - opponentHeight) {
    opponentY = displayHeight - opponentHeight;
  }
}

// ===================================================
// Drawing
// ===================================================
void drawGame() {
  canvas.fillScreen(BLACK);

  // Draw paddles
  canvas.fillRect(playerX, playerY, 5, playerHeight, WHITE);
  canvas.fillRect(opponentX, opponentY, 5, opponentHeight, WHITE);

  // Draw ball
  canvas.fillRect(ballX, ballY, ballSize, ballSize, WHITE);

  canvas.pushSprite(0, 0);
}

// ===================================================
// Game Loop
// ===================================================
void game_mainloop() {
  bool isGameOver = false;

  while (!isGameOver) {
    M5Cardputer.update();

    // --- Delta time ---
    uint32_t now = millis();
    deltaTime = (now - lastFrameTime) / 1000.0f;
    lastFrameTime = now;

    // --- Update ---
    handlePlayerInput();
    updateOpponent();
    updateBall();

    // --- Draw ---
    drawGame();
  }
}

// ===================================================
// Arduino Loop
// ===================================================
void loop() {
  game_mainloop();
}
