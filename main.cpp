#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Change to 0x3F if 0x27 doesn't work
LiquidCrystal_I2C lcd(0x27, 16, 2);

// -------- PIN DEFINITIONS --------
#define HALL_PIN   34
#define TOUCH_PIN  35

#define RED        25
#define GREEN      26
#define BLUE       27

// -------- RGB FUNCTION (COMMON ANODE) --------
// LOW = ON
// HIGH = OFF
void setRGB(bool r, bool g, bool b) {
  digitalWrite(RED,   r ? LOW : HIGH);
  digitalWrite(GREEN, g ? LOW : HIGH);
  digitalWrite(BLUE,  b ? LOW : HIGH);
}

void setup() {
  Serial.begin(115200);

  pinMode(HALL_PIN, INPUT);
  pinMode(TOUCH_PIN, INPUT);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);

  // Turn RGB OFF initially
  setRGB(false, false, false);

  lcd.init();
  lcd.backlight();

  lcd.setCursor(0, 0);
  lcd.print("System Ready");
  delay(2000);
  lcd.clear();
}

void loop() {

  bool hallState  = digitalRead(HALL_PIN);   // LOW when magnet detected
  bool touchState = digitalRead(TOUCH_PIN);  // HIGH when touched

  // ----- LCD DISPLAY -----
  lcd.setCursor(0, 0);
  lcd.print("Hall: ");
  lcd.print(hallState == LOW ? "YES " : "NO  ");

  lcd.setCursor(0, 1);
  lcd.print("Touch:");
  lcd.print(touchState == HIGH ? "YES " : "NO  ");

  // ----- RGB LOGIC -----
  if (hallState == LOW && touchState == HIGH) {
    setRGB(false, true, false);   // GREEN
  }
  else if (hallState == LOW) {
    setRGB(true, false, false);   // RED
  }
  else if (touchState == HIGH) {
    setRGB(false, false, true);   // BLUE
  }
  else {
    setRGB(false, false, false);  // OFF
  }

  delay(200);
}