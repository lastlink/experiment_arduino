#include <LiquidCrystal.h>

const int rs = 8, en = 9, d4 = 4, d5 = 5, d6 = 6, d7 = 7;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);
void setup() {
  // put your setup code here, to run once:
  lcd.begin(16, 2);
  lcd.print("spd volt tmp");
}
int readButton() {
  int x = analogRead(A0);

  if (x < 50) return 0;   // RIGHT
  if (x < 200) return 1;  // UP
  if (x < 400) return 2;  // DOWN
  if (x < 600) return 3;  // LEFT
  if (x < 800) return 4;  // SELECT

  return 5;  // NONE
}

int volt = 12;  // example
int tmp = 25;   // example

void loop() {

  lcd.setCursor(0, 1);
  switch (readButton()) {
    case 0:
      lcd.print("RIGHT ");
      volt+=1;
      break;
    case 1:
      lcd.print("UP    ");
      tmp+=1;
      break;
    case 2:
      lcd.print("DOWN  ");
      tmp-=1;
      break;
    case 3:
      lcd.print("LEFT  ");
      volt-=1;
      break;
    case 4:
      lcd.print("SELECT");
      volt = 12;
      tmp = 25;
      break;
    default:
      // lcd.print("NONE  ");

      int spd = millis() / 1000;  // example

      char line[17];  // 16 chars + null terminator

      // Format: 3 numbers, each in a 4‑char field
      sprintf(line, "%4d %4d %4d", spd, volt, tmp);

      lcd.print(line);
      break;
  }
  delay(150);
}
