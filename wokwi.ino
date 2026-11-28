#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Pin connections
int sensor = A0;
int buzzer = 8;
int red = 9;
int green = 10;

int threshold = 500;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(buzzer, OUTPUT);
  pinMode(red, OUTPUT);
  pinMode(green, OUTPUT);

  // Starting message
  lcd.setCursor(0, 0);
  lcd.print("ALCOHOL DETECTOR");
  lcd.setCursor(0, 1);
  lcd.print("System Starting");

  delay(2000);
  lcd.clear();
}

void loop() {

  // Read potentiometer value
  int alcoholLevel = analogRead(sensor);

  // Display alcohol level
  lcd.setCursor(0, 0);
  lcd.print("Level: ");
  lcd.print(alcoholLevel);
  lcd.print("    ");

  // Alcohol detected
  if (alcoholLevel > threshold) {

    lcd.setCursor(0, 1);
    lcd.print("ALCOHOL DETECTED");

    digitalWrite(red, HIGH);
    digitalWrite(green, LOW);

    tone(buzzer, 1000);
  }

  // Safe condition
  else {

    lcd.setCursor(0, 1);
    lcd.print("SAFE            ");

    digitalWrite(red, LOW);
    digitalWrite(green, HIGH);

    noTone(buzzer);
  }

  delay(300);
}