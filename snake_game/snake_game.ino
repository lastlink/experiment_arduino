#include <LiquidCrystal.h>

const int rs = 8, en = 9, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

#define WIDTH 16
#define HEIGHT 2

// Snake state
int snakeX[32];
int snakeY[32];
int snakeLength = 3;
int dir = 1; // 0=LEFT,1=RIGHT,2=UP,3=DOWN

// Food
int foodX, foodY;

// Custom characters
byte snakeHead[8] = {
  B00100,
  B01110,
  B11111,
  B11111,
  B11111,
  B01110,
  B00100,
  B00000
};

byte foodChar[8] = {
  B00000,
  B00100,
  B01110,
  B11111,
  B01110,
  B00100,
  B00000,
  B00000
};

int readButton() {
  int x = analogRead(A0);
  if (x < 50)   return 0;  // RIGHT
  if (x < 200)  return 1;  // UP
  if (x < 400)  return 2;  // DOWN
  if (x < 600)  return 3;  // LEFT
  if (x < 800)  return 4;  // SELECT
  return 5; // NONE
}

void spawnFood() {
  foodX = random(0, WIDTH);
  foodY = random(0, HEIGHT);
}

void setup() {
  lcd.begin(16, 2);
  lcd.createChar(0, snakeHead);
  lcd.createChar(1, foodChar);

  // Initial snake position
  snakeX[0] = 5; snakeY[0] = 0;
  snakeX[1] = 4; snakeY[1] = 0;
  snakeX[2] = 3; snakeY[2] = 0;

  spawnFood();
}

void loop() {
  // Read input
  int b = readButton();
  if (b == 0) dir = 1;     // RIGHT
  if (b == 3) dir = 0;     // LEFT
  if (b == 1) dir = 2;     // UP
  if (b == 2) dir = 3;     // DOWN

  // Move snake body
  for (int i = snakeLength - 1; i > 0; i--) {
    snakeX[i] = snakeX[i - 1];
    snakeY[i] = snakeY[i - 1];
  }

  // Move head
  if (dir == 0) snakeX[0]--;
  if (dir == 1) snakeX[0]++;
  if (dir == 2) snakeY[0]--;
  if (dir == 3) snakeY[0]++;

  // Wrap around edges
  if (snakeX[0] < 0) snakeX[0] = WIDTH - 1;
  if (snakeX[0] >= WIDTH) snakeX[0] = 0;
  if (snakeY[0] < 0) snakeY[0] = HEIGHT - 1;
  if (snakeY[0] >= HEIGHT) snakeY[0] = 0;

  // Check food
  if (snakeX[0] == foodX && snakeY[0] == foodY) {
    snakeLength++;
    spawnFood();
  }

  // Draw screen
  lcd.clear();
  for (int i = 0; i < snakeLength; i++) {
    lcd.setCursor(snakeX[i], snakeY[i]);
    lcd.write(byte(0));
  }

  lcd.setCursor(foodX, foodY);
  lcd.write(byte(1));

  delay(200);
}
