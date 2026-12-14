#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Servo.h>
#include <DHT.h>

// Pin Definitions
#define LDR_PIN       A0
#define POT_PIN       A1
#define DHTPIN        5
#define DHTTYPE       DHT22

#define UP_BUTTON     4   // Moved from Pin 1 to avoid Serial TX conflict
#define SELECT_BUTTON 2
#define DOWN_BUTTON   3

#define TRIG_PIN      8
#define ECHO_PIN      7
#define SERVO_PIN     9
#define BUZZER_PIN    12
#define LED_PIN       LED_BUILTIN

// OLED Display Settings
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// Objects
DHT dht(DHTPIN, DHTTYPE);
Servo myservo;

// Global Variables
int menu = 1;
uint8_t currentContrast = 128;

// Custom Bitmaps
static const unsigned char PROGMEM image_Layer_4_bits[] = {
  0xff,0xff,0x3f,0xff,0xcf,0xff,0xf0,0xff,0xff,0x3f,0xff,0xcf,0xff,0xf0,
  0xff,0xff,0x3f,0xff,0xcf,0xff,0xf0,0xff,0xff,0x3f,0xff,0xcf,0xff,0xf0,
  0xf0,0x00,0x00,0xf0,0x0f,0x00,0x00,0xf0,0x00,0x00,0xf0,0x0f,0x00,0x00,
  0xff,0xff,0x00,0xf0,0x0f,0x00,0x00,0xff,0xff,0x00,0xf0,0x0f,0x00,0x00,
  0xff,0xff,0x00,0xf0,0x0f,0x00,0x00,0xff,0xff,0x00,0xf0,0x0f,0x00,0x00,
  0x00,0x0f,0x00,0xf0,0x0f,0x00,0x00,0x00,0x0f,0x00,0xf0,0x0f,0x00,0x00,
  0xff,0xff,0x00,0xf0,0x0f,0xff,0xf0,0xff,0xff,0x00,0xf0,0x0f,0xff,0xf0,
  0xff,0xff,0x00,0xf0,0x0f,0xff,0xf0,0xff,0xff,0x00,0xf0,0x0f,0xff,0xf0
};

static const unsigned char PROGMEM image_display_brightness_bits[] = {
  0x01,0x00,0x21,0x08,0x10,0x10,0x03,0x80,0x8c,0x62,0x48,0x24,0x10,0x10,
  0x10,0x10,0x10,0x10,0x48,0x24,0x8c,0x62,0x03,0x80,0x10,0x10,0x21,0x08,
  0x01,0x00,0x00,0x00
};

static const unsigned char PROGMEM image_moon_bits[] = {
  0x04,0x10,0x1c,0x10,0x38,0x54,0x78,0x38,0x71,0x6d,0xf0,0x38,0xf0,0x54,
  0xf0,0x10,0xf8,0x10,0xf8,0x06,0x7e,0x1c,0x7f,0xfc,0x3f,0xf8,0x1f,0xf0,
  0x07,0xc0,0x00,0x00
};

void setup() {
  Serial.begin(115200);
  dht.begin();

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(UP_BUTTON, INPUT_PULLUP);
  pinMode(DOWN_BUTTON, INPUT_PULLUP);
  pinMode(SELECT_BUTTON, INPUT_PULLUP);

  myservo.attach(SERVO_PIN);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;); // Halt if OLED fails
  }

  display.setTextColor(SSD1306_WHITE);
  display.setTextWrap(false);
  display.ssd1306_command(SSD1306_SETCONTRAST);
  display.ssd1306_command(currentContrast);

  welcomeScreen();
  updateMenu(); // Show menu immediately after boot
}

void loop() {
  if (!digitalRead(DOWN_BUTTON)) {
    menu++;
    updateMenu();
    delay(100);
    while (!digitalRead(DOWN_BUTTON));
  }
  if (!digitalRead(UP_BUTTON)) {
    menu--;
    updateMenu();
    delay(100);
    while (!digitalRead(UP_BUTTON));
  }
  if (!digitalRead(SELECT_BUTTON)) {
    while (!digitalRead(SELECT_BUTTON)); // Wait for release before entering
    executeOption();
    updateMenu();
    delay(100);
  }
}

void updateMenu() {
  if (menu < 1) menu = 1;
  if (menu > 6) menu = 6;

  display.clearDisplay();
  display.setTextSize(1);
  display.drawLine(0, 11, 127, 11, SSD1306_WHITE);
  display.setCursor(26, 1);
  display.print("SELECT OPTION");

  switch (menu) {
    case 1:
      display.setCursor(10, 17); display.print("* DISTANCE");
      display.setCursor(15, 29); display.print("SERVO TEST");
      display.setCursor(15, 41); display.print("TEMPERATURE");
      display.setCursor(15, 53); display.print("LDR SENSOR");
      break;
    case 2:
      display.setCursor(15, 17); display.print("DISTANCE");
      display.setCursor(10, 29); display.print("* SERVO TEST");
      display.setCursor(15, 41); display.print("TEMPERATURE");
      display.setCursor(15, 53); display.print("LDR SENSOR");
      break;
    case 3:
      display.setCursor(15, 17); display.print("DISTANCE");
      display.setCursor(15, 29); display.print("SERVO TEST");
      display.setCursor(10, 41); display.print("* TEMPERATURE");
      display.setCursor(15, 53); display.print("LDR SENSOR");
      break;
    case 4:
      display.setCursor(15, 17); display.print("DISTANCE");
      display.setCursor(15, 29); display.print("SERVO TEST");
      display.setCursor(15, 41); display.print("TEMPERATURE");
      display.setCursor(10, 53); display.print("* LDR SENSOR");
      break;
    case 5:
      display.setCursor(10, 17); display.print("* TIMER");
      display.setCursor(15, 29); display.print("SETTINGS");
      break;
    case 6:
      display.setCursor(15, 17); display.print("TIMER");
      display.setCursor(10, 29); display.print("* SETTINGS");
      break;
  }

  display.display();
  digitalWrite(LED_PIN, HIGH);
  delay(50);
  digitalWrite(LED_PIN, LOW);
}

void executeOption() {
  switch (menu) {
    case 1: distance(); break;
    case 2: servoTest(); break;
    case 3: temperature(); break;
    case 4: LDR(); break;
    case 5: showTime(); break;
    case 6: contrast(); break;
  }
}

void welcomeScreen() {
  display.clearDisplay();
  display.drawBitmap(37, 14, image_Layer_4_bits, 52, 16, SSD1306_WHITE);
  display.drawRect(4, 35, 120, 14, SSD1306_WHITE);
  display.display();

  for (int i = 0; i <= 116; i += 4) {
    display.fillRect(6, 37, i, 10, SSD1306_WHITE);
    display.display();
    delay(40);
  }
  buzzer();
  delay(300);
}

void distance() {
  display.clearDisplay();
  display.setCursor(10, 27);
  display.println("ULTRASONIC RUNNING");
  display.display();
  delay(400);

  while (true) {
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // 30000 us timeout (~5m max) prevents hanging if no echo returns
    long duration = pulseIn(ECHO_PIN, HIGH, 30000);
    int distCm = (duration == 0) ? 0 : (duration * 0.034 / 2);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(40, 4);
    display.println("DISTANCE");

    display.setTextSize(2);
    display.setCursor(28, 29);
    if (duration == 0) {
      display.println("OUT RNG");
    } else {
      display.print(distCm);
      display.println(" cm");
    }
    display.setTextSize(1);
    display.display();

    delay(100);

    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
  }
}

void servoTest() {
  display.clearDisplay();
  display.setCursor(33, 27);
  display.println("LOADING...");
  display.display();
  delay(400);

  while (true) {
    int potVal = analogRead(POT_PIN);
    int angle = map(potVal, 0, 1023, 0, 180);
    myservo.write(angle);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(25, 4);
    display.println("POTENTIOMETER");
    display.setTextSize(2);
    display.setCursor(42, 15);
    display.print(potVal);

    display.setTextSize(1);
    display.setCursor(31, 35);
    display.print("SERVO ANGLE");
    display.setTextSize(2);
    display.setCursor(44, 46);
    display.print(angle);
    display.print((char)247); // Degree symbol
    display.setTextSize(1);
    display.display();

    delay(20);

    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
  }
}

void temperature() {
  display.clearDisplay();
  display.setCursor(33, 27);
  display.println("LOADING...");
  display.display();

  unsigned long lastRead = 0;
  float temp = NAN;
  float hum = NAN;

  while (true) {
    // DHT22 requires at least 2000ms between readings
    if (millis() - lastRead >= 2000 || lastRead == 0) {
      lastRead = millis();
      temp = dht.readTemperature();
      hum = dht.readHumidity();

      display.clearDisplay();
      if (isnan(temp) || isnan(hum)) {
        display.setTextSize(1);
        display.setCursor(25, 28);
        display.println("Sensor Error");
      } else {
        display.setTextSize(1);
        display.setCursor(31, 4);
        display.println("TEMPERATURE");
        display.setTextSize(2);
        display.setCursor(28, 15);
        display.print(temp, 1);
        display.print((char)247);
        display.print("C");

        display.setTextSize(1);
        display.setCursor(40, 35);
        display.println("HUMIDITY");
        display.setTextSize(2);
        display.setCursor(40, 46);
        display.print(hum, 0);
        display.print("%");
      }
      display.setTextSize(1);
      display.display();
    }

    delay(50); // Keeps exit button responsive

    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
  }
}

void LDR() {
  display.clearDisplay();
  display.setCursor(20, 27);
  display.println("LDR Brightness");
  display.display();
  delay(400);

  while (true) {
    int ldrValue = analogRead(LDR_PIN);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.print("LDR Value: ");
    display.println(ldrValue);

    if (ldrValue > 550) {
      display.drawBitmap(56, 18, image_display_brightness_bits, 15, 16, SSD1306_WHITE);
      display.setCursor(46, 40);
      display.print("BRIGHT");
    } else {
      display.drawBitmap(56, 18, image_moon_bits, 16, 16, SSD1306_WHITE);
      display.setCursor(52, 40);
      display.print("DARK");
    }
    display.display();
    delay(100);

    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
  }
}

void showTime() {
  unsigned long elapsedMs = 0;
  unsigned long lastTick = millis();
  bool running = true;

  while (true) {
    unsigned long now = millis();
    if (running) {
      elapsedMs += (now - lastTick);
    }
    lastTick = now;

    unsigned long totalSec = elapsedMs / 1000;
    unsigned int mins = totalSec / 60;
    unsigned int secs = totalSec % 60;

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(46, 4);
    display.print("TIMER");

    display.setTextSize(2);
    display.setCursor(34, 24);
    if (mins < 10) display.print("0");
    display.print(mins);
    display.print(":");
    if (secs < 10) display.print("0");
    display.print(secs);

    display.setTextSize(1);
    display.setCursor(10, 52);
    display.print(running ? "UP:Pause  DN:Reset" : "UP:Start  DN:Reset");
    display.display();

    if (!digitalRead(UP_BUTTON)) {
      running = !running;
      delay(150);
      while (!digitalRead(UP_BUTTON));
    }
    if (!digitalRead(DOWN_BUTTON)) {
      elapsedMs = 0;
      delay(150);
      while (!digitalRead(DOWN_BUTTON));
    }
    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
    delay(50);
  }
}

void contrast() {
  while (true) {
    int potValue = analogRead(POT_PIN);
    currentContrast = map(potValue, 0, 1023, 0, 255);

    display.ssd1306_command(SSD1306_SETCONTRAST);
    display.ssd1306_command(currentContrast);

    display.clearDisplay();
    display.setTextSize(1);
    display.setCursor(20, 10);
    display.print("OLED CONTRAST");
    display.setTextSize(2);
    display.setCursor(44, 30);
    display.print(currentContrast);
    display.setTextSize(1);
    display.display();

    delay(50);

    if (!digitalRead(SELECT_BUTTON)) {
      while (!digitalRead(SELECT_BUTTON));
      break;
    }
  }
}

void buzzer() {
  for (int i = 0; i < 2; i++) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_PIN, HIGH);
    delay(100);
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_PIN, LOW);
    delay(100);
  }
}