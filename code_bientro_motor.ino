#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);
/* – Nối LCD I2C
LCD I2C → Arduino Uno:
VCC → 5V
GND → GND
SDA → A4
SCL → A5
 – Nối biến trở
Biến trở 3 chân:
Chân trái → 5V
Chân phải → GND
Chân giữa → A0
 – Nối driver motor
in1 → D6
in2 → D7
ENA→ D5
Nguồn motor:
VCC → 12V 
GND → GND 
OUT1/OUT2 → motor JGY-370*/ 
int potPin = A0;
int in1 = 6;
int in2 = 7;
int ENA = 5;

void setup() {
  lcd.init();
  lcd.backlight();

  pinMode(in1, OUTPUT);
  pinMode(in2, OUTPUT);
  pinMode(ENA, OUTPUT);
}

void loop() {
  int adcValue = analogRead(potPin);
  int angle = map(adcValue, 0, 1023, -360, 360);

  int speedPct = map(abs(angle), 0, 360, 0, 340);
  if (speedPct > 340) speedPct = 340;

  int pwmValue = map(speedPct, 0, 340, 0, 255);

  if (angle > 10) {
    digitalWrite(in1, HIGH);
    digitalWrite(in2, LOW);
    analogWrite(ENA, pwmValue);
  } 
  else if (angle < -10) {
    digitalWrite(in1, LOW);
    digitalWrite(in2, HIGH);
    analogWrite(ENA, pwmValue);
  } 
  else {
    speedPct = 0;
    analogWrite(ENA, 0);
  }

  
  String s1 = "Goc:" + String(angle);
  int pos = (16 - s1.length()) / 2;
  if (pos < 0) pos = 0;

  
  lcd.setCursor(0, 0);
  lcd.print("                "); 
  lcd.setCursor(pos, 0);
  lcd.print(s1);

  
  lcd.setCursor(0, 1);
  lcd.print("                "); 
  lcd.setCursor(0, 1);

  if (speedPct == 0) {
    lcd.print("Dung ");
  }
  else if (angle > 0) {
    lcd.print("Thuan ");
  } 
  else {
    lcd.print("Nghich ");
  }

  lcd.print("Toc do:");
  lcd.print(speedPct);

  delay(120);
}
