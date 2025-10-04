#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

// === OLED DISPLAY ===
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// === PIN CONFIGURATION ===
#define JOY_X_PIN   34    // Joystick X-axis analog pin
#define BUZZER_PIN  15    // Buzzer pin
#define GREEN_LED   26    // Indicates coin collected
#define RED_LED     27    // Indicates collision

// === GAME STATE VARIABLES ===
int carLane = 1;            // 0: left, 1: center, 2: right
int coinLane = 1;
int obsLane = 2;
int coinY = -10;            // Starting Y-position for coin
int obsY = -50;             // Starting Y-position for obstacle
int coinSpeed = 2;          // Initial game speed
unsigned long score = 0;
int lives = 3;
bool gameOver = false;
unsigned long lastSpeedUp = 0;
const unsigned long speedInterval = 5000; // Speed increases every 5 seconds

// X-coordinates for each lane (left, center, right)
int laneX[3] = {14, 58, 102};

void setup() {
  Serial.begin(115200);

  // Pin setup
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  // OLED initialization
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("OLED display not found. Check wiring.");
    while (true);
  }

  display.setTextColor(SSD1306_WHITE);

  startupAnimation();
  resetGame();
}

void loop() {
  if (!gameOver) {
    updateCarLane();
    updateObjects();
    checkCollision();
    checkCoinCollect();
    increaseSpeedOverTime();
    drawGame();
    delay(80);
  } else {
    showGameOver();
    delay(5000);
    resetGame();
  }
}

// === STARTUP ANIMATION ===
void startupAnimation() {
  display.clearDisplay();
  display.setTextSize(2);
  display.setCursor(10, 25);
  display.print(" CAR GAME");
  display.display();

  tone(BUZZER_PIN, 1000, 200);
  digitalWrite(GREEN_LED, HIGH);
  delay(600);
  tone(BUZZER_PIN, 1500, 200);
  digitalWrite(RED_LED, HIGH);
  delay(600);
  noTone(BUZZER_PIN);
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  delay(1000);
}

// === READ JOYSTICK & UPDATE CAR LANE ===
void updateCarLane() {
  int joyVal = analogRead(JOY_X_PIN);
  Serial.print("Joystick X: ");
  Serial.print(joyVal);

  if (joyVal < 1400) {
    carLane = 0;  // Move to left lane
    Serial.println(" → Left Lane");
  }
  else if (joyVal > 2700) {
    carLane = 2;  // Move to right lane
    Serial.println(" → Right Lane");
  }
  else {
    carLane = 1;  // Stay in middle lane
    Serial.println(" → Middle Lane");
  }
}


// === UPDATE COIN & OBSTACLE POSITION ===
void updateObjects() {
  coinY += coinSpeed;
  obsY += coinSpeed;

  if (coinY > SCREEN_HEIGHT) {
    coinY = -10;
    do {
      coinLane = random(0, 3);
    } while (coinLane == obsLane); // Avoid overlap
  }

  if (obsY > SCREEN_HEIGHT) {
    obsY = -50;
    do {
      obsLane = random(0, 3);
    } while (obsLane == coinLane);
  }
}

// === COLLISION CHECK ===
void checkCollision() {
  if (obsY >= SCREEN_HEIGHT - 14 && carLane == obsLane) {
    lives--;
    Serial.println("Collision! Lives left: " + String(lives));
    digitalWrite(RED_LED, HIGH);
    tone(BUZZER_PIN, 200, 400);
    delay(200);
    digitalWrite(RED_LED, LOW);
    obsY = -50;

    if (lives <= 0) {
      gameOver = true;
      Serial.println("Game Over!");
    }
  }
}

// === COIN COLLECTION CHECK ===
void checkCoinCollect() {
  if (coinY >= SCREEN_HEIGHT - 14 && carLane == coinLane) {
    score++;
    Serial.println("Coin collected! Score: " + String(score));
    coinY = -10;
    coinLane = random(0, 3);
    digitalWrite(GREEN_LED, HIGH);
    tone(BUZZER_PIN, 1200, 100);
    delay(100);
    digitalWrite(GREEN_LED, LOW);
  }
}

// === SPEED INCREASE HANDLER ===
void increaseSpeedOverTime() {
  unsigned long now = millis();
  if (now - lastSpeedUp >= speedInterval && coinSpeed < 8) {
    coinSpeed++;
    lastSpeedUp = now;
    Serial.println("Speed increased to: " + String(coinSpeed));
  }
}

// === DRAW GAME FRAME ===
void drawGame() {
  display.clearDisplay();

  // Draw coin
  int coinX = laneX[coinLane] - 3;
  display.fillCircle(coinX, coinY, 4, SSD1306_WHITE);

  // Draw obstacle
  int obsX = laneX[obsLane] - 4;
  display.fillRect(obsX, obsY, 8, 4, SSD1306_WHITE);

  // Draw car
  int carX = laneX[carLane] - 6;
  int carY = SCREEN_HEIGHT - 10;
  drawCar(carX, carY);

  // Lane dividers
  display.drawLine(42, 0, 42, SCREEN_HEIGHT, SSD1306_WHITE);
  display.drawLine(85, 0, 85, SCREEN_HEIGHT, SSD1306_WHITE);

  // HUD: Score & Lives
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("Coins:");
  display.print(score);
  display.setCursor(80, 0);
  display.print("Lives:");
  display.print(lives);

  display.display();
}

// === CUSTOM CAR DRAWING ===
void drawCar(int x, int y) {
  display.fillRect(x, y, 12, 6, SSD1306_WHITE);        // Car body
  display.fillRect(x + 3, y - 3, 6, 3, SSD1306_WHITE); // Car top
  display.drawPixel(x, y + 6, SSD1306_WHITE);          // Left wheel
  display.drawPixel(x + 11, y + 6, SSD1306_WHITE);     // Right wheel
}

// === GAME OVER SCREEN ===
void showGameOver() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(30, 20);
  display.print("  GAME OVER!");
  display.setCursor(10, 40);
  display.print("   Final Coins: ");
  display.print(score);
  display.display();

  tone(BUZZER_PIN, 500, 600);
  digitalWrite(RED_LED, HIGH);
  delay(600);
  digitalWrite(RED_LED, LOW);
}

// === RESET GAME STATE ===
void resetGame() {
  carLane = 1;
  coinLane = random(0, 3);
  obsLane = (coinLane + 1) % 3;
  coinY = -10;
  obsY = -50;
  coinSpeed = 2;
  score = 0;
  lives = 3;
  gameOver = false;
  lastSpeedUp = millis();
  Serial.println("Game reset. Ready to play!");
}
